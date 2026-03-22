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
 
const int MID = 1e5 + 7;
 
struct SegTree {
    int n; 
    vector<ll> t;
 
    void init(int n_) {
        n = n_;
        t.assign(2*n, 0);
    }
 
    void build(const vector<ll>& a) {
        // leaves
        for (int i = 0; i < n; i ++) {
            t[n+i] = a[i];
        }
    }

    void add(int l, int r, ll u) {
        l += n; r += n;
        while (l <= r) {
            if (l & 1) t[l++] += u;
            if (!(r & 1)) t[r--] += u;
            l >>= 1; r >>= 1;
        }
    }
 
    ll get(int pos) {
        ll res = 0;
        for (int p = pos + n; p > 0; p >>= 1) {
            res += t[p];
        }
        return res;
    }
};
 
signed main() {
    boost;
 
    int n, q; cin >> n >> q;
    vector<ll> a(n);
 
    for (int i = 0; i < n; i ++) cin >> a[i];
 
    SegTree st;
    st.init(n);
    st.build(a);
 
    while (q--) {
        int k; cin >> k;
 
        if (k == 1) {
            int a, b, u;
            cin >> a >> b >> u;
            a--; b--;
            st.add(a,b,u);
        } else if (k == 2) {
            int a; cin >> a;
            a--;
            cout << st.get(a) << '\n';
        }
    }
 
    return 0;
}