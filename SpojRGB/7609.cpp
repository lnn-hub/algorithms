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

    int n; cin >> n;  
    vector<long long> dp(n+1,0);
    dp[0] = 1;
    dp[1] = 1;

    for (int i = 2; i <= n; i ++) {
        if (i > 0) dp[2 * i] = dp[i] + 1;
        if (i > 0) dp[2 * i + 2] = dp[2 * i + 1] - dp[i];
    }

    cout << dp[n] << '\n';
    return 0;
}