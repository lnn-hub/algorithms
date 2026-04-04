#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;

struct Node {
    ll sum;
    ll prefix;
    ll suffix;
    ll ans;
};

struct Tree {
    int n, h;
    vector<Node> t;
    vector<ll> lazy;
    vector<bool> check;

    Node merge(Node left, Node right) {
        Node parent;
        
        parent.sum = left.sum + right.sum;
        parent.prefix = max(left.prefix, left.sum + right.prefix);
        parent.suffix = max(right.suffix, right.sum + left.suffix);
        parent.ans = max({0LL, left.ans, right.ans, left.suffix + right.prefix});
        return parent;
    }
    Node make_node(ll val, int k) {
        Node res;
        res.sum = val * k;
        if (val >= 0) {
            res.prefix = val * k;
            res.suffix = val * k;
            res.ans = val * k;
        } else {
            res.prefix = 0;
            res.suffix = 0;
            res.ans = 0;
        }
        return res;
    }
    void init(int n_) {
        n = 1; 
        h = 0;
        while (n < n_) {
            n <<= 1;
            h++;
        }
        t.assign(2*n,{0, 0, 0, 0});
        lazy.assign(n,0);
        check.assign(n,false);
    }
    void build(const vector<ll>& a) {
        for (int i = 0; i < sz(a); i ++) t[n+i] = make_node(a[i], 1);
        for (int i = n-1; i > 0; i --) t[i] = merge(t[i<<1], t[i<<1|1]);
    }
    void apply(int p, ll val, int k) {
        t[p] = make_node(val,  k);
        if (p < n) { lazy[p] = val, check[p] = true; };
    }
    void push(int p) {
        for (int s = h; s > 0; s --) {
            int i = p >> s;
            if (check[i]) {
                apply(i << 1, lazy[i], 1 << ( s - 1));
                apply(i << 1 | 1, lazy[i], 1 << ( s - 1));
                check[i] = false;
            }
        }
    }
    void build_up(int p) {
        int k = 2;
        while (p > 1) {
            p >>= 1;
            if (check[p]) t[p] = make_node(lazy[p], k);
            else t[p] = merge(t[p<<1], t[p<<1|1]);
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
    ll query() {
        return t[1].ans;
    }
};

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<ll> arr(n,0);

    Tree st;
    st.init(n);
    st.build(arr);
    // cout << st.query(0, n-1) << '\n';

    while (m--) {
        int l, r; ll u;
        cin >> l >> r >> u;
        
        st.update(l,r-1,u);
        cout << st.query() << '\n';
    }
    return 0;
}