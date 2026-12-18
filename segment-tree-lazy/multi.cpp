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
const int mod = 1e9 + 7;
const ll INF = 1e18;

struct Tree {
    int n, h;
    vector<ll> t, lazy;
    vector<bool> check;

    void init(int n_) {
        n = 1;
        h = 0;
        while (n < n_) {
            n <<= 1;
            h++;
        }
        t.assign(2*n, INF);
        lazy.assign(n, 0);
        check.assign(n, false);
    }
    void build(const vector<ll> &a) {
        for (int i = 0; i < (int)a.size(); i ++) t[n+i] = a[i];
        for (int i = n-1; i > 0; i --) t[i] = min(t[i<<1], t[i<<1|1]);
    }
    void apply(int p, ll u) {
        t[p] += u;
        if (p < n) { lazy[p] += u; check[p] = true; }
    }
    void push(int p) {
        for (int s = h; s > 0; s --) {
            int i = p >> s;
            if (check[i]) {
                apply(i << 1, lazy[i]);
                apply(i << 1 | 1, lazy[i]);
                lazy[i] = 0;
                check[i] = false;
            }
        }
    }
    void build_up(int p) {
        while (p > 1) {
            p >>= 1;
            t[p] = min(t[p<<1], t[p<<1|1]) + lazy[p];
        }
    }
    void update(int l, int r, ll u) {
        l += n; r += n;
        int left = l, right = r;

        push(left); 
        push(right);

        while (l <= r) {
            if (l & 1) apply(l++, u);
            if (!(r & 1)) apply(r--, u);
            l >>= 1; r >>= 1;
        }

        build_up(left);
        build_up(right);
    }
    ll query(int l, int r) {
        l += n; r += n;
        push(l);
        push(r);

        ll res = INF;

        while (l <= r) {
            if (l & 1) res = min(res, t[l++]);
            if (!(r & 1)) res = min(res, t[r--]);
            l >>= 1; r >>= 1;
        }
        return res;
    }
};
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m; cin >> n >> m;
    vector<ll> arr(n);
    Tree st;
    st.init(n);
    st.build(arr);

    while (m--) {
        int type; cin >> type;

        if (type == 1) {
            int l, r, u;
            cin >> l >> r >> u;
            st.update(l,r-1,u);
        } else if (type == 2) {
            int l, r;
            cin >> l >> r;
            cout << st.query(l,r-1) << '\n';
        }
    }
    return 0;
}
