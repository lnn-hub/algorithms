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
    vector<ll> t, lazy;

    void init(int n_) {
        n = 1;
        h = 0;
        while (n < n_) {
            n <<= 1;
            h++;
        };
        t.assign(2*n,0);
        lazy.assign(n,0);
    }
    void build(const vector<ll>& a) {
        for (int i = 0; i < sz(a); i ++) t[n+i] = 0;
        for (int i = n-1; i > 0; i --) t[i] = t[i<<1] + t[i<<1|1];
    }
    void apply(int p, ll u, int k) {
        t[p] += u * k;
        if (p < n) lazy[p] += u;
    }
    void push(int p) {
        for (int s = h; s > 0; s --) {
            int i = p >> s;
            if (lazy[i]) {
                apply(i << 1, lazy[i], 1 << (s - 1));
                apply(i << 1 | 1, lazy[i], 1 << (s - 1));
                lazy[i] = 0;
            }
        }
    }
    void build_up(int p) {
        int s = 1;
        while (p > 1) {
            p >>= 1;
            int k = 1 << s;
            t[p] = t[p<<1] + t[p<<1|1] + lazy[p] * k;
            s++;
        }
    }
    void udpate(int l, int r, ll u) {
        l += n; r += n;
        int left = l, right = r;

        push(left);
        push(right);

        int k = 1;
        while (l <= r) {
            if (l & 1) apply(l++, u, k);
            if (!(r & 1)) apply(r--, u, k);
            l >>= 1; r >>= 1; k <<= 1;
        }

        build_up(left);
        build_up(right);
    }
    ll query(int l, int r) {
        ll res = 0;
        l += n; r += n;

        push(l);
        push(r);

        while (l <= r) {
            if (l & 1) res += t[l++];
            if (!(r & 1)) res += t[r--];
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
            int l, r, u; cin >> l >> r >> u;
            r--;
            st.udpate(l,r,u);
        } else if (type == 2) {
            int l, r; cin >> l >> r;
            r--;
            cout << st.query(l,r) << '\n';
        }  
    }
    return 0;
}