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
    vector<ll> dp(n+1);
    dp[0] = 1;

    for (int i = 0; i <= n; i ++) {
        for (int dice = 1; dice <= 6; dice ++) {
            if (i - dice >= 0) {
                dp[i] = (dp[i] + dp[i - dice]) % mod; 
            }
        }
    }
    cout << dp[n] << en;
    return 0;
}