import java.util.Scanner;
import java.util.Arrays;

public class a {
    public static void solve(Scanner sc) {
        int n = sc.nextInt();
        String s = sc.next();

        int maxLen = 0;
        int curLen = 0;

        for (int i = 0; i < s.length(); i ++) {
            if (s.charAt(i) == '#') {
                curLen ++;
                maxLen = Math.max(maxLen, curLen);
            } else {
                curLen = 0;
            }
        }

        if (maxLen == 0) {
            System.out.println(0);
        } else {
            System.out.println((maxLen + 1) / 2);
        }
    }
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int t = sc.nextInt();
        while (t-- > 0) { 
            solve(sc); 
        }
    }
}
