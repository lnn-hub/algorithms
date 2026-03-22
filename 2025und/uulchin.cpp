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
const ll INF = (ll)4e18;
const int MOD = 1e9;

signed main() {
    boost;

    int n; cin >> n;
    vector<int> a(n);
    for (int &i : a) cin >> i;

    vector<ll> dp(n,0);
    dp[0] = 1;

    for (int i = 0; i < n; i ++) {
        if (i + 1 < n && a[i+1] >= a[i]) {
            dp[i+1] = (dp[i+1] + dp[i]) % MOD;
        }
        if (i + 2 < n && a[i+2] >= a[i]) {
            dp[i+2] = (dp[i+2] + dp[i]) % MOD;
        }
    }
    
    cout << dp[n-1] << '\n';
    return 0;
}