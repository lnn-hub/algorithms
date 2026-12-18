#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, amount; cin >> n >> amount;
    vector<int> arr(n);
    for (int &i : arr) cin >> i;

    vector<ll> dp(amount+1, INT_MAX);
    dp[0]=0;

    for (int i = 1; i <= amount; i ++) {
        for (int a : arr) {
            if (i - a >= 0) {
                dp[i] = min(dp[i], dp[i-a]+1);
            }
        }
    }
    if (dp[amount] == INT_MAX) cout << -1;
    else cout << dp[amount];
    return 0;
}