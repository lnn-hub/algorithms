package Div3;
import java.util.Scanner;

public class b {
    static void solve(Scanner sc) {
        int n = sc.nextInt();
        boolean condition = true;
        long temp = 0;
        
        for (int i = 1; i <= n; i ++) {
            int el = sc.nextInt();
            if (!condition) continue;

            if (el > i) {
                temp += el - i;
            } else if (el < i && i - el <= temp) {
                temp -= i - el;
            } else if (i == el) {
                continue;
            } else {
                condition = false;
            }
        }
        if (condition) System.out.println("YES");
        else System.out.println("NO");
    }
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int t = sc.nextInt();
        while (t -- > 0) solve(sc);
    }
}
