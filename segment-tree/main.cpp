#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct SegTree3 {
    int n;
    vector<ll> tsum;
    vector<ll> tmin;
    vector<ll> tmax;

    void init(int n_) {
        n = n_;
        tsum.assign(2 * n, 0);
        tmin.assign(2 * n, (ll)4e18);
        tmax.assign(2 * n, (ll)-4e18);
    }

    void build(const vector<ll>& a) {
        for (int i = 0; i < n; i++) {
            tsum[n + i] = a[i];
            tmin[n + i] = a[i];
            tmax[n + i] = a[i];
        }
        for (int i = n - 1; i >= 1; i--) {
            int L = i << 1;
            int R = i << 1 | 1;
            tsum[i] = tsum[L] + tsum[R];
            tmin[i] = min(tmin[L], tmin[R]);
            tmax[i] = max(tmax[L], tmax[R]);
        }
    }

    void update(int pos, ll val) {
        int p = pos + n;
        tsum[p] = val;
        tmin[p] = val;
        tmax[p] = val;
        for (p >>= 1; p; p >>= 1) {
            int L = p << 1;
            int R = p << 1 | 1;
            tsum[p] = tsum[L] + tsum[R];
            tmin[p] = min(tmin[L], tmin[R]);
            tmax[p] = max(tmax[L], tmax[R]);
        }
    }

    void query(int l, int r, ll &sum, ll &mn, ll &mx) {
        sum = 0;
        mn  = (ll)4e18;
        mx  = (ll)-4e18;

        l += n;
        r += n;
        while (l <= r) {
            if (l & 1) {
                sum += tsum[l];
                mn = min(mn, tmin[l]);
                mx = max(mx, tmax[l]);
                l++;
            }
            if (!(r & 1)) {
                sum += tsum[r];
                mn = min(mn, tmin[r]);
                mx = max(mx, tmax[r]);
                r--;
            }
            l >>= 1;
            r >>= 1;
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<ll> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    SegTree3 st;
    st.init(n);
    st.build(a);

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int idx; ll val;
            cin >> idx >> val;
            --idx;
            st.update(idx, val);
        } else {
            int l, r;
            cin >> l >> r;
            --l; --r;
            ll sum, mn, mx;
            st.query(l, r, sum, mn, mx);
            cout << sum << " " << mn << " " << mx << "\n";
        }
    }
    return 0;
}