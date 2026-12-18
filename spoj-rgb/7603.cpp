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

    set<int> s;
    for (int i = 0; i < k; i ++) {
        int val; cin >> val;
        s.insert(val);
    }

    vector<ll> dp(n+1, 0);
    dp[0] = 1;

    for (int i = 1; i <= n; i ++) {
        if (!s.count(i)) {
            if (!s.count(i-1) && i - 1 >= 0) dp[i] += dp[i-1];
            if (!s.count(i-2) && i - 2 >= 0) dp[i] += dp[i-2];
            if (!s.count(i-3) && i - 3 >= 0) dp[i] += dp[i-3];
        } else {
            dp[i] = 0;
        }
    }

    cout << dp[n] << '\n';
    return 0;
}