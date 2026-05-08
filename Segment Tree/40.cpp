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

struct Tree {
    int n; 
    vector<ll> t;

    void init(int n_) {
        n = 1;
        while (n < n_) n <<= 1;
        t.assign(2*n, 0);
    }
    void build(const vector<ll> &a) {
        for (int i = 0; i < sz(a); i ++) t[i+n] = (1LL << a[i]);
        for (int i = n-1; i > 0; i --) t[i] = t[i<<1] | t[i<<1|1];
    }
    void update(int pos, int u) {
        int p = pos + n;
        t[p] = (1LL << u);
        for (p >>= 1; p; p >>= 1) {
            t[p] = t[p<<1] | t[p<<1|1];
        }
    }
    ll query(int l, int r) {
        l += n; r += n;
        ll mask = 0LL;

        while (l <= r) {
            if (l & 1) mask |= t[l++];
            if (!(r & 1)) mask |= t[r--];
            l >>= 1; r >>= 1;
        }
        return mask;
    }
};
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, q; cin >> n >> q;
    vector<ll> arr(n);
    for (ll &i : arr) cin >> i;

    Tree st;
    st.init(n);
    st.build(arr);

    while (q--) {
        int type; cin >> type;

        if (type == 1) {
            int l, r; cin >> l >> r;
            ll mask = st.query(l-1, r-1);
            cout << __builtin_popcountll(mask) << en;
        } else if (type == 2) {
            int k, u; cin >> k >> u;
            st.update(k-1, u);
        }
    }
    return 0;
}
