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

const int N = 1e9 + 7;

signed main() {
    boost;

    int n, k; cin >> n >> k; 
    
    vector<ll> dp(n+1,0);
    dp[0] = 1;
    dp[1] = 1;

    for (int i = 2; i <= n; i ++) {
        if (i == k) {
            dp[i] = 0;
        } else {
            dp[i] = dp[i-1] + dp[i-2];
        }
    }

    cout << dp[n] << '\n';
    return 0;
}





