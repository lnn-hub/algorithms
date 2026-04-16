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

struct Node {
    int mn;
    int count;
};

struct Tree {
    int n; 
    vector<Node> t;

    Node merge(Node a, Node b) {
        if (a.mn < b.mn) return a;
        if (b.mn < a.mn) return b;
        return {a.mn, a.count + b.count};
    }
    void init (int n_) {
        n = n_;
        t.assign(2*n, {INF, 0});
    }
    void build(const vector<ll>& a) {
        for (int i = 0; i < n; i ++) t[i+n] = {(int)a[i], 1};
        for (int i = n-1; i > 0; i --) t[i] = merge(t[i<<1], t[i<<1|1]);
    }
    void update(int pos, int u) {
        int p = pos + n;
        t[p] = {(int)u, 1};
        for (p >>= 1; p; p >>= 1) {
            t[p] = merge(t[p<<1], t[p<<1|1]);
        }
    }  
    Node query(int l, int r) {
        l += n; r += n;
        Node left = {INF, 0}, right = {INF, 0};

        while (l <= r) {
            if (l & 1)  left = merge(left, t[l++]);
            if (!(r & 1)) right = merge(right, t[r--]);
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

    while (m--) {
        int type, l, r;
        cin >> type >> l >> r;

        if (type == 1) {
            st.update(l, r);
        } else if (type == 2) {
            cout << st.query(l, r-1).mn << " " << st.query(l, r-1).count << '\n';
        }
    }
    return 0;
}