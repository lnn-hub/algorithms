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
const ll INF = (ll)4e18;

struct Tree {
    int n;
    vector<ll> t;

    void init(int n_) {
        n = n_;
        t.assign(2*n,-INF);
    }
    void build(const vector<ll>& a) {
        for (int i = 0; i < n; i ++) {
            t[n+i] = a[i];
        }
        for (int i = n-1; i > 0; i --) {
            t[i] = max(t[i<<1], t[i<<1|1]);
        }
    }
    ll query(int l, int r) {
        ll mx = -INF;
        ll res = 0;
        l += n; r += n;

        while (l <= r) {
            if (l & 1) {
                if (mx < t[l]) {
                    mx = t[l];
                    ++res;
                    // cout << mx << " : " << res << '\n';
                } else if (mx == t[l]) {
                    mx = t[l];
                } else {
                    break;
                }
                l++;
            }
            if (!(r & 1)) {
                if (mx < t[r]) {
                    mx = t[r];
                    ++res;
                    // cout << mx << " : " << res << '\n';
                } else if (mx == t[r]) {
                    mx = t[r];
                } else {
                    break;
                }
                r--;
            }
            l >>= 1; r >>= 1;
        }
        return res;
    }
};

signed main() {
    boost; 

    ll n, q; cin >> n >> q;
    vector<ll> a(n);
    for (ll& i : a) cin >> i;

    Tree st;
    st.init(n);
    st.build(a);

    while (q--) {
        int l, r; cin >> l >> r; 
        l--; r--;

        cout << st.query(l,r) << '\n';
    }

    return 0;
}