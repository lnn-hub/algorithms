#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;
const int mod = 1e9 + 7;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    vector<vector<char>> grid(n+1, vector<char> (n+1));
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= n; j ++) {
            cin >> grid[i][j];
        }
    }

    vector<vector<ll>> dp(n+1, vector<ll> (n+1, 0));
    if (grid[1][1] == '.') {
        dp[1][1] = 1;
    } else {
        cout << 0;
        exit(0);
    }

    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= n; j ++) {
            if (i == 1 && 1 == 0) continue;
            if (grid[i][j] == '*') {
                dp[i][j] == 0;
                continue;
            }
            dp[i][j] = (dp[i][j] + dp[i-1][j] + dp[i][j-1]) % mod;
        }
    }
    cout << dp[n][n];
    return 0;
}