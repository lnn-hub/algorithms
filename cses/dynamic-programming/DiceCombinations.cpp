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

    int n; cin >> n;

    vector<ll> dp(n+1,0);
    dp[0] = 1;

    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= 6; j ++) {
            if (i - j >= 0) {
                dp[i] = (dp[i] + dp[i - j]) % MOD;
            }
        }
    }

    cout << dp[n] << '\n';    
    return 0;
}