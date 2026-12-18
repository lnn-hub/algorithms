#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;
typedef unsigned long long ull;

const int mod = 1e9 + 7;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, k; cin >> n >> k;
    vector<int> coins(n);
    for (int &i : coins) cin >> i;

    vector<ll> dp(k+1, INT_MAX);
    dp[0] = 0;

    for (int i = 0; i <= k; i ++) {
        for (int coin : coins) {
            if (i - coin >= 0) {
                dp[i] = min(dp[i], dp[i-coin]+1);
            }
        }
    }
    if (dp[k] == INT_MAX) cout << -1 << en;
    else cout << dp[k] << en;
    return 0;   
}
