#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;
typedef unsigned long long ull;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, q; cin >> n >> q;
    vector<int> arr(n+1);
    for (int i = 1; i <= n; i ++) cin >> arr[i];

    vector<ll> pref(n+1);
    pref[0] = 0;
    
    for (int i = 1; i <= n; i ++) {
        pref[i] = pref[i-1] + arr[i];
    }

    while (q--) {
        int l, r; cin >> l >> r;
        cout << pref[r] - pref[l-1] << en;
    }
    return 0;
}
