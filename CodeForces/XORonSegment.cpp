#include <bits/stdc++.h>
#include <numeric>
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

struct Tree {
    int n;
    vector<ll> t;

    void init(int n_) {
        n = n_;
        t.assign(2*n, 0);
    }

    void build(const vector<ll>& a) {
        for (int i = 0; i < n; i ++) {
            t[n+i] = a[i];
        }
        for (int i = n-1; i > 0; i --) {
            t[i] = t[i << 1] + t[i << 1 | 1];
        }
    }

    void build(int pos, int x) {
        int p = pos + n;
        t[p] ^= x;

        for (p >>= 1; p; p >>= 1) {
            t[p] = t[p << 1] + t[p << 1 | 1];
        }
    }

    void rangeXor(int l, int r, int x) {
        // l += n; r += n;

        for (int i = l; i <= r; i ++) {
            build(i,x);
        }
    }

    ll query(int l, int r) {
        ll res = 0;
        l += n; r += n;

        while (l <= r) {
            if (l & 1) res += t[l++];
            if (!(r & 1)) res += t[r--];
            l >>= 1; r >>= 1;
        }

        return res;
    }
};

void solve() {
    int n; cin >> n;

    vector<ll> a(n);
    for (int i = 0; i < n; i ++) cin >> a[i];

    Tree st;
    st.init(n);
    st.build(a);

    ll m; cin >> m;
    while (m--) {
        int ok; cin >> ok;

        if (ok == 1) {
            int l, r; cin >> l >> r;
            l--; r--;
            cout << st.query(l,r) << '\n';
        } else if (ok == 2) {
            int l, r, x; cin >> l >> r >> x;
            l--; r--;
            st.rangeXor(l,r,x);
        }
    }
}

signed main() {
    boost;

    int t = 1; 
    // cin >> t;
    while (t--) solve();

    return 0;
}