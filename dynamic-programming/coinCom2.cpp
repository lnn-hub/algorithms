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

    int n, x; cin >> n >> x;
    vector<int> arr(n);
    for (int &i : arr) cin >> i;

    vector<ll> dp(x+1);
    dp[0] = 1;

    for (int a : arr) {
        for (int i = a; i <= x; i ++) {
            if (i - a >= 0) {
                dp[i] = (dp[i] + dp[i - a]) % mod;
            }
        }
    }
    cout << dp[x] << en;
    return 0;
}