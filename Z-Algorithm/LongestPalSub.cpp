#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pb push_back
#define ff first
#define ss second
#define _ << " " <<
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define all(x) (x).begin(), (x).end()

const int N = 1e9 + 7;
const ll INF = (ll)4e18;

    int test(string s, int l, int r, int n) {
        while (l >= 0 && r < n && s[l] == s[r]) {
            l--; r++;
        }
        return r - l - 1;
    }
    string longestPalindrome(string s) {
        int n = s.size();
        int mxLen = 0;
        int ind = -1;

        for (int i = 0; i < n; i ++) {
            int len1 = test(s, i, i, n);
            int len2 = test(s, i, i+1, n);
            int len = max(len1, len2);

            if (mxLen < len) {
                mxLen = len;
                ind = i - (len - 1) / 2;
            }
        }
        return s.substr(ind,mxLen);
    }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s = "babad";
    cout << longestPalindrome(s) << '\n';
    
    string s1 = "cbbd";
    cout << longestPalindrome(s1) << '\n';

    return 0;
}