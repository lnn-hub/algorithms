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
    int m = n;
    long double ans = 0;

    while (n--) {
        double val; cin >> val;

        ans += val;
    }

    cout << fixed << setprecision(2) << ans / (double)m << '\n';
    return 0;
}

