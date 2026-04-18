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
    vector<ll> tmax, tmin, lazy;

    void init(int n_) {
        n = 1;
        h = 0;
        while (n < n_) {
            n <<= 1;
            h++;
        }
        tmax.assign(2*n, -INF);
        tmin.assign(2*n, INF);
        lazy.assign(n, 0);
    }
    void build(const vector<ll>& a) {
        for (int i = 0; i < sz(a); i ++) {
            tmax[n+i] = a[i];
            tmin[n+i] = a[i];
        }
        for (int i = n-1; i > 0; i --) {
            tmax[i] = max(tmax[i<<1], tmax[i<<1|1]);
            tmin[i] = min(tmin[i<<1], tmin[i<<1|1]);
        }
    }
    void apply(int p, ll val) {
        tmin[p] += val;
        tmax[p] += val;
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
            tmax[p] = max(tmax[p<<1], tmax[p<<1|1]) + lazy[p];
            tmin[p] = min(tmin[p<<1], tmin[p<<1|1]) + lazy[p];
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
        ll mx = -INF;
        l += n; r += n;

        push(l);
        push(r);

        while (l <= r) {
            if (l & 1) {
                mn = min(mn, tmin[l]);
                mx = max(mx, tmax[l]);
                l++;
            }
            if (!(r & 1)) {
                mn = min(mn, tmin[r]);
                mx = max(mx, tmax[r]);
                r--;
            }
            l >>= 1; r >>= 1;
        }
        return mx - mn;
    }
};
 
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll n, m;
    cin >> n >> m;

    vector<ll> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    Tree st;
    st.init(n);
    st.build(a);

    while (m--) {
        int type; 
        cin >> type;
        if (type == 1) {
            int l, r; ll val;
            cin >> l >> r >> val;
            l--; r--;
            st.update(l, r, val);
        } else if (type == 2) {
            int l, r;
            cin >> l >> r;
            l--; r--;
            cout << st.query(l, r) << en;
        }
    }
    return 0;
}