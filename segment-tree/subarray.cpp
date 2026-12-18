#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pb push_back
#define ff first
#define ss second
#define _ << " " <<
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define all(x) (x).begin(), (x).end()

const int N = 1e9 + 7;
const ll INF = (ll)4e18;

struct Node {
    ll sum;
    ll pref;
    ll suff;
    ll ans;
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
    void build(const vector<ll>& a) {
        for (int i = 0; i < (int)a.size(); i ++) {
            t[n+i] = {a[i], max(0LL, a[i]), max(0LL, a[i]), max(0LL, a[i])};
        }
        for (int i = n-1; i > 0; i --) {
            t[i] = merge(t[i<<1], t[i<<1|1]);
        }
    }
    void update(int pos, ll val) {
        int p = pos + n;
        t[p] = {val, max(0LL, val), max(0LL, val), max(0LL, val)};
        for (p >>= 1; p>0; p >>= 1) {
            t[p] = merge(t[p<<1], t[p<<1|1]);
        }
    }
    Node query (int l, int r) {
        l += n; r += n;
        Node left = {0,0,0,0}, right = {0,0,0,0};

        while (l <= r) {
            if (l & 1) left = merge(left, t[l++]);
            if (!(r & 1)) right = merge(t[r--], right);
            l >>= 1; r >>= 1;
        }
        return merge(left, right);
    }
};

signed main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr);

    int n, q; cin >> n >> q;
    vector<ll> arr(n);
    for (ll &i : arr) cin >> i;

    Tree st;
    st.init(n);
    st.build(arr);

    while (q--) {
        int a, b; 
        cin >> a >> b; 
        a--; b--;
        cout << st.query(a,b).ans << '\n';
    }
    return 0;
}