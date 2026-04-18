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
    int n, h;
    vector<ll> t, lazy;

    void init(int n_) {
        n = 1;
        h = 0;
        while (n < n_) {
            n <<= 1;
            h++;
        }
        t.assign(2*n, INF);
        lazy.assign(n, 0);
    }
    void build(const vector<ll>& a) {
        for (int i = 0; i < sz(a); i ++) t[n+i] = a[i];
        for (int i = n-1; i > 0; i --) t[i] = min(t[i<<1], t[i<<1|1]);
    }
    void apply(int p, ll val) {
        if (t[p] != INF) t[p] += val;
        else t[p] = val;
        
        if (p < n) lazy[p] += val;
    }
    void push(int p) {
        for (int s = h; s > 0; s --) {
            int i = p >> s;
            if (lazy[i] != 0) {
                apply(i << 1, lazy[i]);
                apply(i << 1 | 1, lazy[i]);
                lazy[i] = 0;
            }
        }
    }
    void build_up(int p) {
        while (p > 1) {
            p >>= 1;
            t[p] = min(t[p<<1], t[p<<1|1]) + lazy[p];
        }
    }
    void update(int l, int r, int val) {
        l += n; r += n;
        int left = l, right = r;

        push(left);
        push(right);

        while (l <= r) {
            if (l & 1) apply(l++, val);
            if (!(r & 1)) apply(r--, val);
            l >>= 1; r >>= 1;
        }

        build_up(left);
        build_up(right);
    }
    ll query(int l, int r) {
        ll mn = INF;
        l += n; r += n;

        push(l);
        push(r);

        while (l <= r) {
            if (l & 1) mn = min(mn, t[l++]);
            if (!(r & 1)) mn = min(mn, t[r--]);
            l >>= 1; r >>= 1;
        }
        return mn;
    }
};

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
 
    int n; cin >> n;
    vector<ll> arr(n);
    for (auto& i : arr) cin >> i;
    int m; cin >> m;
    cin.ignore(); 
 
    Tree st;
    st.init(n);
    st.build(arr);
 
    while (m--) {
        string line;
        getline(cin, line);
 
        stringstream ss(line);
        vector<ll> v;
        ll x;
 
        while (ss >> x) v.pb(x);
            if (v.size() == 2) {
            int l = v[0];
            int r = v[1];
            if (l > r) {
                cout << min(st.query(l, n-1), st.query(0, r)) << '\n';
            } else {
                cout << st.query(l, r) << '\n';
            }
        } else if (v.size() == 3) {
            int l = v[0];
            int r = v[1];
            ll val = v[2];
 
            if (l > r) {
                st.update(l, n-1, val);
                st.update(0, r, val);
            } else {
                st.update(l, r, val);
            }
        }
    }
 
    return 0;
}