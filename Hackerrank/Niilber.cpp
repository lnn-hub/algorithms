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

struct SegTree {
    int n; 
    vector<ll> tmin, tmax;

    void init(int n_) {
        n = n_;
        // while (n < n_) n <<= 1;
        tmin.assign(2*n, (ll)4e18);
        tmax.assign(2*n, (ll)-4e18);
    }

    void build(const vector<ll>& a) {
        for (int i = 0; i < n; i ++) {
            tmin[i+n] = a[i];
            tmax[i+n] = a[i];
        }
        for (int i = n-1; i >= 1; i --) {
            int L = i << 1;
            int R = i << 1 | 1;
            tmin[i] = min(tmin[L], tmin[R]);
            tmax[i] = max(tmax[L], tmax[R]);
        }
    }

    void query(int l, int r, ll &mn, ll &mx) {
        mn = (ll)4e18;
        mx = (ll)-4e18;

        l += n;
        r += n;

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
            l >>= 1;
            r >>= 1;
        }
    }
};

signed main() {
    boost;

    int n; cin >> n;
    ll ans = 0;

    vector<ll> a(n);
    for (int i = 0; i < n; i ++) cin >> a[i];

    SegTree st;
    st.init(n);
    st.build(a);

    for (int i = 0; i < n; i ++) {
        for (int j = i; j < n; j ++) {
            ll mn, mx;
            st.query(i, j, mn, mx);
            ans += (mx / mn);
        }
    }

    cout << ans << '\n';
    return 0;
}