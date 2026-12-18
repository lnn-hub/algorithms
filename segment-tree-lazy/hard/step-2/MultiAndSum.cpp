#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;
const ll MOD = 1e9 + 7;

struct Tree {
    int n, h; 
    vector<ll> t, lazy;

    void init(int n_) {
        n = 1; 
        h = 0;
        while (n < n_) {
            n <<= 1;
            h++;
        }
        t.assign(2*n,0);
        lazy.assign(n,1);
    }
    void build(const vector<ll>& a) {
        for (int i = 0; i < sz(a); i ++) t[n+i] = a[i];
        for (int i = n-1; i > 0; i --) t[i] = (t[i<<1] + t[i<<1|1]) % MOD;
    }
    void apply(int p, ll val) {
        t[p] = (t[p] * val) % MOD;
        if (p < n) lazy[p] = (lazy[p] * val) % MOD; 
    }
    void push(int p) {
        for (int s = h; s > 0; s --) {
            int i = p >> s;
            if (lazy[i] != 1) {
                apply(i<<1, lazy[i]);
                apply(i<<1|1, lazy[i]);
                lazy[i] = 1;
            }
        }
    }
    void build_up(int p) {
        while (p > 1) {
            p >>= 1;
            t[p] = (t[p<<1] + t[p<<1|1]) % MOD * lazy[p] % MOD;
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
    ll query(int l, int r) {
        ll res = 0;
        l += n; r += n;

        push(l);
        push(r);

        while (l <= r) {
            if (l & 1) res = (res + t[l++]) % MOD;
            if (!(r & 1)) res = (res + t[r--]) % MOD;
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
    vector<ll> arr(n,1);

    Tree st;
    st.init(n);
    st.build(arr);

    while (m--) {
        int type; cin >> type;

        if (type == 1) {
            int l, r, u;
            cin >> l >> r >> u;
            r--;
            st.update(l,r,u);
        } else if (type == 2) {
            int l, r; cin >> l >> r;
            r--;
            cout << st.query(l,r) << '\n';
        }
    }

    return 0;
}