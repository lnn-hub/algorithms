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
        t.assign(2*n, (ll)4e18);
    }

    void build(const vector<ll>& a) {
        for (int i = 0; i < n; i++) {
            t[n+i] = a[i];
        }
        for (int i = n-1; i > 0; i --) {
            t[i] = min(t[i << 1], t[i << 1 | 1]);
        }
    }
    void update(int pos, int val) {
        int p = pos + n;
        t[p] = val;

        for (p >>= 1; p; p >>= 1) {
            t[p] = min(t[p << 1], t[p << 1 | 1]);
        }
    }

    ll query(int l, int r) {
        ll res = 0;

        for (int i = 0; i < n; i ++) {
            if (t[n+i] <= r && t[n+i] >= l) res ++;
        }

        return res;
    }
};


signed main() {
    boost;

    ll n, q;
    cin >> n >> q;

    vector<ll> arr(n);
    for (int i = 0; i < n; i ++) cin >> arr[i];

    Tree st;
    st.init(n);
    st.build(arr);

    while (q--) {
        char c; cin >> c;

        if (c == '?') {
            int l, r; cin >> l >> r;

            cout << st.query(l,r) << '\n';
        } else if (c == '!') {
            int l, r; 
            cin >> l >> r; l--;

            st.update(l,r);
        }
    }

    return 0;
}