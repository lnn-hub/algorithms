package Div3;
import java.util.Scanner;

public class segment {
    static class Tree {
        int n;
        long[] t;

        public Tree(int n_) {
            n = n_;
            t = new long[2 * n];
        }
        public void build(int[] arr) {
            for (int i = 0; i < n; i ++) t[i+n] = arr[i];
            for (int i = n-1; i > 0; i --) t[i] = t[i<<1] + t[i<<1|1];
        }    
        public void update(int pos, int u) {
            int p = pos + n;
            t[p] = u;

            for (p >>= 1; p > 0; p >>= 1) {
                t[p] = t[p<<1] + t[p<<1|1];
            }
        }  
        public long query(int l, int r) {
            l += n; r += n;
            long result = 0;
    
            while (l < r) {
                if ((l & 1) == 1) result += t[l++];
                if ((r & 1) == 1) result += t[--r];
                l >>= 1; 
                r >>= 1;
            }
            return result;
        }
    }
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        int m = sc.nextInt();

        int[] arr = new int[n];
        for (int i = 0; i < n; i ++) {
            arr[i] = sc.nextInt();
        }

        Tree st = new Tree(n);
        st.build(arr);
        
        while (m -- > 0) {
            int type = sc.nextInt();

            if (type == 1) {
                int pos = sc.nextInt();
                int v = sc.nextInt();
                st.update(pos, v);
            } else if (type == 2) {
                int l = sc.nextInt();
                int r = sc.nextInt();
                System.out.println(st.query(l, r));
            }
        }
    }
}
