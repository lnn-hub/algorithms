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
    int n, h;
    vector<int> t, lazy;
    vector<bool> check;

    void init(int n_) {
        n = 1;
        h = 0;
        while (n < n_) {
            n <<= 1;
            h++;
        }
        t.assign(2*n, 0);
        lazy.assign(n, 0);
        check.assign(n, false);
    }
    void build(const vector<int>& a) {
        for (int i = 0; i < sz(a); i ++) t[n+i] = a[i];
        for (int i = n-1; i > 0; i --) t[i] = t[i<<1] + t[i<<1|1];
    }
    void apply(int p, int u) {
        t[p] = u;
        if (p < n) {
            check[p] = true;
            lazy[p] = u;
        }
    }
    void push(int p) {
        for (int s = h; s > 0; s --) {
            int i = p >> s;
            if (check[i]) {
                apply(i<<1, lazy[i]);
                apply(i<<1|1, lazy[i]);
                check[i] = false;
            }
        }
    }
    void build_up(int p) {
        while (p > 1) {
            p >>= 1;
            if (check[p]) t[p] = lazy[p];
            t[p] = t[p<<1] + t[p<<1|1];
        }
    }
    void update(int l, int r) {
        l += n; r += n;
        int left = l, right = r;

        push(left);
        push(right);

        while (l <= r) {
            if (l & 1) {
                if (t[l] == 0) apply(l++, 1);
                else apply(l++, 0);
            }
            if (!(r & 1)) {
                if (t[r] == 0) apply(r--, 1);
                else apply(r--, 0);
            }
            l >>= 1; r >>= 1;
        }

        build_up(left);
        build_up(right);
    }
    int query(int l, int r, int k) {
        l += n; r += n;
        
        push(l);
        push(r);

        int v = 1;
        while (v < n) {
            int L = v >> 1;
            if (t[L] >= k) v = L;
            else {
                k -= t[L];
                v = L | 1;
            }
        }
        return v - n;
    }
};
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m; 
    cin >> n >> m;
    vector<int> arr(n);

    Tree st;
    st.init(n);
    st.build(arr);

    while (m--) {
        int type; cin >> type;

        if (type == 1) {
            int l, r; cin >> l >> r;
            st.update(l, r-1);
        } else if (type == 2) {
            int k; cin >> k;
            cout << st.query(0, n-1, k) << en;
        }
    }
    return 0;
}