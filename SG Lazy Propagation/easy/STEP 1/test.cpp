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
        for (int i = 0; i < sz(a); i ++) t[i+n] = a[i];
        for (int i = n-1; i > 0; i --) t[i] = t[i<<1] + t[i<<1|1];
    }
    void apply(int p, ll val, int k) {
        t[p] = val * k;
        if (p < n) { lazy[p] = val; check[p] = true; };
    }
    void push(int p) {
        for (int s = h; s > 0; s --) {
            int i = p >> s;
            if (check[i]) {
                apply(i << 1, lazy[i], 1 << (s - 1));
                apply(i << 1 | 1, lazy[i], 1 << (s - 1));
                lazy[i] = 0;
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
 
        ll ans = 0;
 
        while (l <= r) {
            if (l & 1) ans += t[l++];
            if (!(r & 1)) ans += t[r--];
            l >>= 1; r >>= 1;
        }
        return ans;
    }
};
 
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
 
    int n, m; 
    cin >> n >> m;
    vector<ll> arr(n);
 
    Tree st;
    st.init(n);
    st.build(arr);
 
    while (m--) {
        int condition; cin >> condition;
 
        if (condition == 1) {
            int l, r, u; cin >> l >> r >> u;
            st.update(l, r-1, u);
        } else if (condition == 2) {
            int l, r; cin >> l >> r;
            cout << st.query(l, r-1) << en;
        }
    }
    return 0;
}