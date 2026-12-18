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
    void build(const vector<ll>& a) {
        for (int i = 0; i < sz(a); i ++) t[n+i] = a[i];
        for (int i = n-1; i > 0; i --) t[i] = t[i<<1] + t[i<<1|1];
    }
    void apply(int p, ll u, int k) {
        t[p] = u * k;
        if (p < n) {lazy[p] = u; check[p] = true; };
    }
    void push(int p) {
        for (int s = h; s > 0; s --) {
            int i = p >> s;
            if (check[i]) {
                apply(i << 1, lazy[i], 1 << (s - 1));
                apply(i << 1 | 1, lazy[i], 1 << (s - 1));
                check[i] = false;
            }
        }
    }
    void build_up(int p) {
        int k = 2;
        while (p > 1) {
            p >>= 1;
            if (check[p]) t[p] = lazy[p] * k;
            else t[p] = t[p<<1] + t[p<<1|1];
            k <<= 1;
        }
    }
    void update(int l, int r, ll u) {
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
        l += n; r += n;

        push(l);
        push(r);
        ll even = 0, odd = 0;

        while (l <= r) {
            if (l & 1) odd += t[l++];
            if (!(r & 1)) even += t[r--];
            l >>= 1; r >>= 1;
        }
        return odd - even;
    }
};

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    vector<ll> arr(n);
    for (ll& i : arr) cin >> i;

    Tree st;
    st.init(n);
    st.build(arr);

    int m; cin >> m;
    while (m--) {
        int type, l, r;
        cin >> type >> l >> r;
        l--; r--;

        if (type == 0) {
            st.update(0, l, r);
        } else if (type == 1) {
            cout << st.query(l, r) << '\n';
        }
    }
    return 0;
}