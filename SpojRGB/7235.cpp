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
    long double ans = 1;

    for (double i = 1; i <= n; i ++) {
        ans *= (1 + (1 / (i * i)));
    }

    cout << fixed << setprecision(3) << ans << '\n';
    return 0;
}

