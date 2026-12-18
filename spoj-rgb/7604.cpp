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

    vector<int> a(n+1);
    for (int i = 1; i <= n; i ++) {
        cin >> a[i];
    }

    vector<long long> dp(n+1, 0);
    dp[1] = a[1];
    dp[2] = a[2];

    for (int i = 3; i <= n; i ++) {
        dp[i] = a[i] + min(dp[i-1], dp[i-2]);
        if (dp[i-1] < dp[i-2]) {
            cout << i-1 << ' ';
        } else {
            cout << i-2 << ' ';
        }
    }

    cout << '\n';
    cout << dp[n] << '\n';
    return 0;
}