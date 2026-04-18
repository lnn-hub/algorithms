#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;
const int INF = 1e9 + 5;

struct Tree {
    int n, h;
    vector<int> t, lazy;

    void init(int n_) {
        n = 1; 
        h = 0;
        while (n < n_) {
            n <<= 1;
            h++;
        }
        t.assign(2*n, -INF);
        lazy.assign(n, 0);
    }
    void build(const vector<int>& a) {
        for (int i = 0; i < sz(a); i ++) t[n+i] = 0;
        for (int i = n-1; i > 0; i --) t[i] = max(t[i<<1], t[i<<1|1]);
    }
    void apply(int p, int val) {
        t[p] += val;
        if (p < n) lazy[p] += val;
    }
    void push(int p) {
        for (int s = h; s > 0; s --) {
            int i = p >> s; 
            if (lazy[i]) {
                apply(i << 1, lazy[i]);
                apply(i << 1 | 1, lazy[i]);
                lazy[i] = 0;
            }
        }
    }
    void build_up(int p) {
        while (p > 1) {
            p >>= 1;
            t[p] = max(t[p<<1], t[p<<1|1]) + lazy[p];
        }
    }
    void update(int l, int r, int val) {
        l += n; r += n;
        int left = l, right = r;

        push(left);
        push(right);

        while (l <= r) {
            if (l & 1) apply(l++, val);
            if (!(r & 1)) apply(r--, val);
            l >>= 1; r >>= 1;
        }

        build_up(left);
        build_up(right);
    }
    int get(int v, int x, int l_bound) {
        int tl = 0, tr = n;

        while (v < n) {
            push(v);
            int tm = (tl + tr) / 2;

            if (l_bound < tm && t[v<<1] >= x) {
                v = v<<1;
                tr = tm;
            } else {
                v = v<<1|1;
                tl = tm;
            }
        }
        return (tl >= l_bound ? tl : -1);
    }
    int query(int x, int l) {
        int original_l = l;
        int r = n - 1;

        l += n; 
        r += n;

        push(l);
        push(r);

        while (l <= r) {
            if (l & 1) {
                if (t[l] >= x) return get(l, x, original_l);
                l++;
            }
            if (!(r & 1)) {
                if (t[r] >= x) return get(r, x, original_l);
                r--;
            }
            l >>= 1;
            r >>= 1;
        }
        return -1;
    }
};

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m; cin >> n >> m;
    vector<int> arr(n);

    Tree st;
    st.init(n);
    st.build(arr);

    while (m--) {
        int type; cin >> type;

        if (type == 1) {
            int l, r, u;
            cin >> l >> r >> u;
            st.update(l, r-1, u);
        } else if (type == 2) {
            int x, l; 
            cin >> x >> l;
            cout << st.query(x, l) << '\n';
        }
    }
    return 0;
}