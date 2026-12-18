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

int change(int amount, vector<int>& coins) {
    vector<unsigned ll> dp(amount+1);
    dp[0] = 1;

    for (int coin : coins) {
        for (int i = coin; i <= amount; i ++) {
            dp[i] += dp[i - coin];
        }
    }
    return dp[amount];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    vector<int> coins = {1,2,5};
    int amount = 5;

    cout << change(amount, coins) << en;
    return 0;
}