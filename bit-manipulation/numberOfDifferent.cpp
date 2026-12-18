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
    vector<ll> t;

    void init(int n_) {
        n = 1; 
        while (n < n_) n <<= 1;
        t.assign(2*n, 0);
    }
    void build(const vector<ll>& a) {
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
        ll res = 0LL;

        while (l <= r) {
            if (l & 1) res |= t[l++];
            if (!(r & 1)) res |= t[r--];
            l >>= 1; r >>= 1;
        }
        return res;
    }
};
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, q; 
    cin >> n >> q;

    vector<ll> arr(n);
    for (ll &a : arr) cin >> a;

    Tree st;
    st.init(n);
    st.build(arr);

    while (q--) {
        int type, a, b; 
        cin >> type >> a >> b;

        if (type == 1) {
            ll mask = st.query(a-1, b-1);
            cout << __builtin_popcountll(mask) << en;
        } else if (type == 2) {
            st.update(a-1, b);
        }
    }
    return 0;
}