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
    vector<int> t;

    void init(int n_) {
        n = n_;
        t.assign(2*n, -1);
    }

    void build(const vector<int>& a) {
        for (int i = 0; i < n; i ++) {
            t[n+i] = a[i];
        }
        for (int i = n-1; i > 0; i --) {
            int L = i << 1;
            int R = i << 1 | 1;
            t[i] = max(t[L], t[R]);
        }
    }

    int query(int l, int r) {
        int mx = -1;
        int left = --l;
        l += n; r += n;

        while (l <= r) {
            if (l & 1) mx = max(mx, t[l++]);
            if (!(r & 1)) mx = max(mx, t[r--]);
            l >>= 1; r >>= 1;
        }

        if (t[left+n] >= mx) return 1;
        return 0;
    }
};

void solve() {
    int n, m; cin >> n >> m; 
    vector<int> arr(n);
    for (int i = 0; i < n; i ++) cin >> arr[i];

    SegTree st;
    st.init(n);
    st.build(arr);
    int ans = 0;

    while (m--) {
        int a, b; 
        cin >> a >> b; a--; b--;

        if (b - a < 2) {
            ans ++;
        } else {
            int mx = st.query(a+1,b-1);
            ans += mx;
        }
    }
    cout << ans << '\n';
}

signed main() {
    boost;

    int t; cin >> t;
    while (t--) solve();

    return 0;
}