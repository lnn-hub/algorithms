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

const ll INF = (ll)4e18;

struct Tree {
    int n; 
    vector<ll> t;

    void init(int n_) {
        n = n_;
        t.assign(2*n,0);
    }
    void build(const vector<ll>& a) {
        for (int i = 0; i < n; i ++) {
            t[n+i] = a[i];
        }
        // for (int i = n-1; i > 0; i --) {
        //     t[i] = t[i << 1] + t[i << 1 | 1];
        // }
    }
    void add(int l, int r, int u) {
        l += n; r += n;

        while (l <= r) {
            if (l & 1) t[l++] += u;
            if (!(r & 1)) t[r] += u;
            l >>= 1; r >>= 1;
        }
    }
    void set(int l, int r, int u) {
        l += n; r += n;

        while (l <= r) {
            if (l & 1) t[l++] = u;
            if (!(r & 1)) t[r] = u;
            l >>= 1; r >>= 1;
        }
    }
    ll query(int l, int r) {
        l += n; r += n;
        ll res = 0;

        while (l <= r) {
            if (l & 1) res += t[l++];
            if (!(r & 1)) res += t[r--];
            l >>= 1; r >>= 1;
        }
        return res;
    }
};

signed main() {
    boost; 

    ll n, q;
    cin >> n >> q;
    vector<ll> arr(n);
    for (ll& i : arr) cin >> i;

    Tree st;
    st.init(n);
    st.build(arr);

    while (q--) {
        int con; cin >> con;

        if (con == 1) {
            int a, b, x; cin >> a >> b >> x;
            --a; --b;

            st.add(a,b,x);
        } else if (con == 2) {
            int a, b, x; cin >> a >> b >> x;
            --a; --b;

            st.set(a,b,x);
        } else if (con == 3) {
            int a, b; cin >> a >> b;
            --a; --b;

            cout << st.query(a,b) << '\n';
        }
    }
    return 0;
}