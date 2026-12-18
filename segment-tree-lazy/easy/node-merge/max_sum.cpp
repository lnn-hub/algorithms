#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;
const ll INF = 1e18 + 5;

struct Node {
    ll sum;
    ll pref;
    ll suff;
    ll best;
};
struct Tree {
    int n; 
    vector<Node> t;

    Node merge(Node a, Node b) {
        Node parent;
        parent.sum = a.sum + b.sum;
        parent.pref = max(a.pref, a.sum + b.pref);
        parent.suff = max(b.suff, b.sum + a.suff);
        parent.best = max({a.best, b.best, a.suff + b.pref});
        return parent;
    }
    Node make_node(ll val) {
        Node res;
        res.sum = val;
        res.pref = max(0LL, val);
        res.suff = max(0LL, val);
        res.best = max(0LL, val);
        return res;
    }
    void init(int n_) {
        n = n_;
        t.assign(2*n, {0,0,0,0});
    }
    void build(const vector<ll>& a) {
        for (int i = 0; i < n; i ++) t[i+n] = make_node(a[i]);
        for (int i = n-1; i > 0; i --) t[i] = merge(t[i<<1], t[i<<1|1]);
    }
    void update(int pos, int u) {
        int p = pos + n;
        t[p] = make_node(u);
        for (p >>= 1; p; p >>= 1) {
            t[p] = merge(t[p<<1], t[p<<1|1]);
        }
    }  
    Node query(int l, int r) {
        l += n; r += n;
        Node left = {0,-INF,-INF,-INF}, right = {0,-INF,-INF,-INF};

        while (l <= r) {
            if (l & 1)  left = merge(left, t[l++]);
            if (!(r & 1)) right = merge(t[r--], right);
            l >>= 1; r >>= 1;
        }
        return merge(left, right);
    }
};
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m; cin >> n >> m;
    vector<ll> arr(n);
    for (auto &i : arr) cin >> i;

    Tree st;
    st.init(n);
    st.build(arr);

    cout << st.query(0,n-1).best << '\n';
    while (m--) {
        int type, l, r;
        cin >> l >> r;

        st.update(l, r);
        cout << st.query(0,n-1).best << '\n';
    }

    return 0;
}