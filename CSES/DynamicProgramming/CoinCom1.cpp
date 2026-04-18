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
#define boost ios::sync_with_stdio(false); cin.tie(nullptr)

const int MOD = 1e9 + 7;

signed main() {
    boost;

    int n, x; 
    cin >> n >> x;

    vector<int> a(n);
    for (auto &i : a) cin >> i;

    vector<ll> dp(x+1,0);
    dp[0] = 1;

    for (int i = 1; i <= x; i ++) {
        for (int coin : a) {
            if (i - coin >= 0) {
                dp[i] = (dp[i] + dp[i-coin]) % MOD;
            }
        }
    }

    cout << dp[x] << '\n';
    return 0;
}