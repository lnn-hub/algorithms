#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;
const ll INF = 1e18;

struct Tree {
    int n;
    vector<ll> t;

    void init(int n_) {
        n = 1;
        while (n < n_) {
            n <<= 1;
        }
        t.assign(2*n, -INF);
    }
    void build(const vector<ll>& a) {
        for (int i = 0; i < sz(a); i ++) t[i+n] = a[i];
        for (int i = n-1; i > 0; i --) t[i] = max(t[i<<1], t[i<<1|1]);
    }
    void update(int pos, ll u) {
        int p = pos + n;
        t[p] = u;

        for (p >>= 1; p; p >>= 1) t[p] = max(t[p<<1], t[p<<1|1]);
    }
    ll query(int x) {
        int l = 0, r = n-1;
        l += n; r += n;

        int v = 1;
        if (t[v] < x) return -1;

        while (v < n) {
            int L = v <<= 1;
            if (t[L] >= x) v = L;
            else v = L|1;
        }
        return v - n;
    }
};
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m; 
    cin >> n >> m;
    vector<ll> arr(n);
    for (auto &a : arr) cin >> a;

    Tree st;
    st.init(n);
    st.build(arr);

    while (m--) {
        int type; cin >> type;
        if (type == 1) {
            int i; ll u; 
            cin >> i >> u;
            st.update(i, u);
        } else if (type == 2) {
            int x; cin >> x;
            cout << st.query(x) << en;
        }
    }
    return 0;
}