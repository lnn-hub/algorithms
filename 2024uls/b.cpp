#include <bits/stdc++.h>
#include <vector>
using namespace std;

#define ll long long
#define pb push_back 
#define ff first
#define ss second
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define all(x) (x).begin(), (x).end()

const int MOD = 1e9 + 7;

ll Won(const vector<int>& a, int sz, int n) {
    vector<ll> b;
    b.reserve(sz - 1);

    for (int i = 0; i < sz; i ++) {
        if (i == n) continue;
        b.push_back(a[i]);
    }

    vector<ll> sums;
    sums.reserve((sz-1) / 2);

    for (int i = 0; i < (sz-1)/2; i ++) {
        sums.pb(b[i] + b[sz-2-i]);
    }

    ll mn = *min_element(all(sums));
    ll mx = *max_element(all(sums));
    return mx - mn;
}

signed main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr);

    ll n; cin >> n;
    vector<int> arr(n);
    for (int &i : arr) cin >> i;
    sort(all(arr));

    ll ans = min(Won(arr, n, 0), Won(arr, n, n-1));
    cout << ans << '\n';
    return 0;  
}