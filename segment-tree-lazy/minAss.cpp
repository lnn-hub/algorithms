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

const ll INF = 2e18;

struct Tree {
    int n, h;
    vector<ll> mx, mn, lazy;
    vector<bool> check;

    void init(int n_) {
        n = 1; 
        h = 0;
        while (n < n_) {
            n <<= 1;
            h++;
        }
        mn.assign(2*n, INF);
        mx.assign(2*n, -INF);
        lazy.assign(n, 0);
        check.assign(n, false);
    }
    void build(const vector<ll> &a) {
        for (int i = 0; i < sz(a); i ++) {
            mn[i+n] = a[i];
            mx[i+n] = a[i];
        }
        for (int i = n-1; i > 0; i --) {
            mn[i] = min(mn[i<<1], mn[i<<1|1]);
            mx[i] = max(mx[i<<1], mx[i<<1|1]);
        }
    }
    void apply(int p, ll u) {
        mn[p] += u;
        mx[p] += u;
        if (p < n) { lazy[p] += u; check[p] = true;}
    }
    void push(int p) {
        for (int s = h; s > 0;  s--) {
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
            mn[p] = min(mn[p<<1], mn[p<<1|1]) + lazy[p];
            mx[p] = max(mx[p<<1], mx[p<<1|1]) + lazy[p];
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

        ll minimum = INF;
        ll maximum = -INF;
        while (l <= r) {
            if (l & 1) {
                minimum = min(minimum, mn[l]);
                maximum = max(maximum, mx[l]);
                l++;
            }
            if (!(r & 1)) {
                minimum = min(minimum, mn[r]);
                maximum = max(maximum, mx[r]);
                r--;
            }
            l >>= 1; r >>= 1;
        }
        return maximum - minimum;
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
            cout << st.query(l,r-1) << en;
        }
    }
    return 0;
}
