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

    int n, amount; 
    cin >> n >> amount;
    vector<int> coins(n);
    for (int &coin : coins) cin >> coin;
    
    vector<ll> dp(amount+1);
    dp[0] = 1;

    for (int i = 1; i <= amount; i ++) {
        for (int coin : coins) {
            if (i - coin >= 0) {
                dp[i] = (dp[i] + dp[i-coin]) % mod;
            }
        }
    }
    cout << dp[amount];
    return 0;
}