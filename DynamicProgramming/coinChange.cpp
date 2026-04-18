#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;

int coinChange(vector<int>& coins, int amount) {
    int ans = INT_MAX;
    vector<int> dp(amount+1, INT_MAX);

    dp[0] = 0;

    for (int i = 1; i <= amount; i ++) {
        for (int coin : coins) {
            if (i - coin >= 0) {
                dp[i] = min(dp[i], dp[i - coin] + 1);
            }
        }
        cout << dp[i] << " ";
    }
    cout << en;
    return dp[amount] == INT_MAX ? -1 : dp[amount];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin.tie(nullptr);

    vector<int> coins = {1,2,5};
    int amount = 11;

    cout << coinChange(coins, amount) << en;
    return 0;
}