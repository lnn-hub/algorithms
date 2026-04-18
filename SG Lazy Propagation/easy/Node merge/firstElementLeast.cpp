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
    ll query(int x, int l, int size) { 
        int v = 1, lx = 0, rx = n;
        if (l >= n) return -1;
        if (t[v] < x) return -1;

        while (rx - lx > 1) {
            int mid = (lx + rx) / 2;

            if (l < mid && t[v<<1] >= x) {
                v = v<<1;
                rx = mid;
            } else {
                v = v<<1 | 1;
                lx = mid;
            }
        }

        if (lx >= size || t[v] < x) return -1;
        return lx;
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
            int x, l; cin >> x >> l;
            cout << st.query(x, l, n) << en;
        }
    }
    return 0;
}