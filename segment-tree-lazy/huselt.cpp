#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;

struct Tree {
    int n; 
    vector<int> tmax, tmin;

    void init(int n_) {
        n = n_;
        tmax.assign(2*n, INT_MIN);
        tmin.assign(2*n, INT_MAX);
    }
    void build(const vector<int>& a) {
        for (int i = 0; i < n; i ++) {
            tmax[n+i] = a[i];
            tmin[n+i] = a[i];
        }
        for (int i = n-1; i > 0; i --) {
            tmin[i] = min(tmin[i<<1], tmin[i<<1|1]);
            tmax[i] = max(tmax[i<<1], tmax[i<<1|1]);
        }
    }
    int query(int l, int r) {
        l--; r--;
        l += n; r += n;

        int mx = INT_MIN;
        int mn = INT_MAX;

        while (l <= r) {
            if (l & 1) {
                mx = max(mx, tmax[l]);
                mn = min(mn, tmin[l]);
            } 
            if (!(r & 1)) {
                mx = max(mx, tmax[r]);
                mn = min(mn, tmin[r]);
            }
            l++; r--;
            l >>= 1; r >>= 1;
        }
        return mx - mn;
    }
};
 
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, q; cin >> n >> q;
    vector<int> arr(n);
    for (int& i : arr) cin >> i;

    Tree st;
    st.init(n);
    st.build(arr);

    while (q--) {
        int l, r; cin >> l >> r;
        cout << st.query(l,r) << '\n';
    }
    return 0;
}