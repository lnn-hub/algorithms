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
        t.assign(2*n, 2e9);
    }
    void build(const vector<int>& a) {
        for (int i = 0; i < n; i ++) {
            t[n+i] = a[i];
        }
        for (int i = n-1; i >= 1; i --) {
            int L = i << 1;
            int R = i << 1 | 1;
            t[i] = min(t[L], t[R]);
        }
    }
    void query(int l, int r, int &mn) {
        mn = 2e9;
        l += n; r += n;

        while (l <= r) {
            if (l & 1) mn = min(t[l++], mn);
            if (!(r & 1)) mn = min(t[r--], mn);
            l >>= 1;
            r >>= 1;
        }
    }
};

void solve() {
    int n; cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i ++) cin >> arr[i];

    SegTree st;
    st.init(n);
    st.build(arr);

    int q; cin >> q;
    while (q--) {
        int l, r; 
        cin >> l >> r;

        int mn;
        st.query(l,r,mn);
        cout << mn << '\n';
    }
}

signed main() {
    boost;

    int t; cin >> t;
    while (t--) solve();

    return 0;
}