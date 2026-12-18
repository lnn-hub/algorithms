#include <bits/stdc++.h>
#include <numeric>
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

void solve() {
    int l = 0, r = 0;
    int x = 0;

    for (int i = 0; i < q; i++) {
        if (i % 64 == 0) {
            l = (b[i / 64] + x) % n;
            r = (b[i / 64 + 1] + x) % n;
        } else {
            l = (l + x) % n;
            r = (r + x) % n;
        }

        if (l > r) swap(l, r);

        int ans = ...;
        x = (ans + 1) % p;
    }
}

signed main() {
    boost;

    int t = 1; 
    // cin >> t;
    while (t--) solve();

    return 0;
}