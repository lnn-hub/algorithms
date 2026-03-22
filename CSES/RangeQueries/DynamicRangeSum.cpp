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
    vector<ll> tsum;
 
    void init(int n_) {
        n = n_;
        tsum.assign(2*n, 0);
    }
 
    void build(const vector<ll>& a) {
        // leaves
        for (int i = 0; i < n; i ++) {
            tsum[n+i] = a[i];
        }
 
        // parents
        for (int i = n-1; i >= 1; i --) {
            int L = i << 1, R = i << 1 | 1;
            tsum[i] = tsum[L] + tsum[R];
        }
    }
 
    void update(int pos, ll val) {
        int p = pos + n;
        tsum[p] = val;
        for (p >>= 1; p >= 1; p >>= 1) {
            int L = p<<1, R = p<<1 | 1;
            tsum[p] = tsum[L] + tsum[R];
        } 
    }
 
    void query(int l, int r, ll &sum) {
        sum = 0;
 
        l += n; r += n;
        while (l <= r) {
            if (l & 1) {
                sum += tsum[l];
                l++;
            }
            if (!(r & 1)) {
                sum += tsum[r];
                r--;
            }
            l >>= 1; r >>= 1;
        }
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
        int k, a, b; 
        cin >> k >> a >> b;
 
        if (k == 1) {
            a--;
            st.update(a,b);
        } else if (k == 2) {
            a--; b--;
            ll sum;
            st.query(a, b, sum);
            cout << sum << '\n';
        }
    }
 
    return 0;
}