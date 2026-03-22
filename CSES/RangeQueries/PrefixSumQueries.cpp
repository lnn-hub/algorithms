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
#define boost ios::sync_with_stdio(false); cin.tie(nullptr)

const int N = 1e9 + 7;

struct Node {
    ll sum, pref;
};

struct Tree {
    ll n;
    vector<Node> t;

    Node merge(Node a, Node b) {
        return {a.sum + b.sum, max(a.pref, a.sum + b.pref)};
    }

    void init(int n_) {
        n = 1;
        while (n < n_) n <<= 1;
        t.assign(2*n, {0,0});
    }
    void build(const vector<ll>& a) {
        for (int i = 0; i < (int)a.size(); i ++) {
            t[n+i] = {a[i], max(0LL, a[i])};
        }
        for (int i = n-1; i > 0; i --) {
            t[i] = merge(t[i << 1], t[i << 1 | 1]);
        }
    }
    void update(ll pos, ll val) {
        ll p = pos + n;
        t[p] = {val, max(0LL, val)};

        for (p >>= 1; p; p >>= 1) {
            t[p] = merge(t[p << 1], t[p << 1 | 1]);
        }
    }
    Node query(int l, int r) {
        Node leftRes = {0,0}, rightRes = {0,0};
        l += n; r += n;

        while (l <= r) {
            if (l & 1) leftRes = merge(leftRes, t[l++]);
            if (!(r & 1)) rightRes = merge(t[r--], rightRes);
            l >>= 1; r >>= 1;
        }

        return merge(leftRes, rightRes);
    }
};

void solve() {
    ll n, q; cin >> n >> q;

    vector<ll> arr(n);
    for (int i = 0; i < n; i ++) cin >> arr[i];

    Tree st;
    st.init(n);
    st.build(arr);

    while (q--) {
        int c, a, b; 
        cin >> c >> a >> b;

        if (c == 1) {
            a--;
            st.update(a,b);
        } else if (c == 2) {
            a--; b--;
            cout << st.query(a,b).pref << '\n';
        }
    }
}

signed main() {
    boost;

    int t = 1;
    while (t--) solve();

    return 0;
}

