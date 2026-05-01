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

struct Node {
    ll sum, pref, suff, ans;
};
struct Tree {
    int n; 
    vector<Node> t;

    Node merge(Node a, Node b) {
        Node res;
        res.sum = a.sum + b.sum;
        res.pref = max(a.pref, a.sum + b.pref);
        res.suff = max(b.suff, b.sum + a.suff);
        res.ans = max({a.ans, b.ans, a.suff + b.pref});
        return res;
    }
    void init(int n_) {
        n = 1;
        while (n < n_) n <<= 1;
        t.assign(2*n, {0,0,0,0});
    }
    void build(const vector<int> &a) {
        for (int i = 0; i < sz(a); i ++) {
            t[i+n] = {a[i], max(a[i], 0), max(a[i], 0), max(a[i], 0)};
        }
        for (int i = n-1; i > 0; i --) {
            t[i] = merge(t[i<<1], t[i<<1|1]);
        }
    }
    void update(int pos, int u) {
        int p = pos + n;
        t[p] = {u, max(u, 0), max(u, 0), max(u, 0)};

        for (p >>= 1; p; p >>= 1) { 
            t[p] = merge(t[p<<1], t[p<<1|1]);
        }
    }
    ll getMax() {
        return t[1].ans;
    }
};
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, q; cin >> n >> q;
    vector<int> arr(n);
    for (int &i : arr) cin >> i;

    Tree st;
    st.init(n);
    st.build(arr);
 
    while (q--) {
        int a, b; 
        cin >> a >> b; a--;
 
        st.update(a,b);
        cout << st.getMax() << '\n';
    }
    return 0;
}
