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
    vector<int> tmax, tmin;

    void init(int n_) {
        n = n_;
        tmax.assign(2*n, (int)-2e9);
        tmin.assign(2*n, (int)2e9);
    }

    void build1(const vector<int> &a) {
        for (int i = 0; i < n; i ++) {
            tmax[n+i] = a[i];
        }
        for (int i = n-1; i > 0; i --) {
            tmax[i] = max(tmax[i << 1], tmax[i << 1 | 1]);
        }
    }

    void build2(const vector<int> &a) {
        for (int i = 0; i < n; i ++) {
            tmin[n+i] = a[i];
        }
        for (int i = n-1; i > 0; i --) {
            tmin[i] = min(tmin[i << 1], tmin[i << 1 | 1]);
        }
    }

    int queryMax(int l, int r) {
        int res = (int)-2e9;
        for (l += n, r += n; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) res = max(res, tmax[l++]);
            if (!(r & 1)) res = max(res, tmax[r--]);
        }

        return res;
    }

    int queryMin(int l, int r) {
        int res = (int)2e9;
        for (l += n, r += n; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) res = min(res, tmin[l++]);
            if (!(r & 1)) res = min(res, tmin[r--]);
        }

        return res;
    }
};

void solve() {
    int n; cin >> n;
    vector<int> a(n), b(n);

    for (int i = 0; i < n; i ++) cin >> a[i];
    for (int i = 0; i < n; i ++) cin >> b[i];

    SegTree st;
    st.init(n);
    st.build1(a);
    st.build2(b);
    ll ans = 0;

    for (int i = 0; i < n; i ++) {
        int l = i, r = n-1;
        int keepA = n, keepB = n;

        while (l <= r) {
            int mid = l + (r - l) / 2;

            int mx = st.queryMax(i,mid);
            int mn = st.queryMin(i,mid);

            if (mx - mn >= 0) {
                keepA = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }

        l = i, r = n-1;

        while (l <= r) {
            int mid = l + (r - l) / 2;

            int mx = st.queryMax(i,mid);
            int mn = st.queryMin(i,mid);

            if (mx - mn > 0) {
                keepB = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }

        ans += (keepB - keepA);
    }

    cout << ans << '\n';
}

signed main() {
    boost;

    solve();
    return 0;
}