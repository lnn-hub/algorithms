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
    ll n;
    vector<set<ll>> t;

    void init(int n_) {
        n = n_;
        t.resize(4*n);
    }   
    void build(const vector<ll>& a) {
        for (int i = 0; i < n; i ++) {
            t[n+i].insert(a[i]);
        }
        for (int i = n-1; i > 0; i --) {
            t[i] = t[i << 1];
            t[i].insert(all(t[i << 1 | 1]));
        }
    }
    int query(ll l, ll r) {
        l += n; r += n;
        set<ll> s;

        while (l <= r) {
            if (l & 1) {
                s.insert(all(t[l]));
                l++;
            }
            if (!(r & 1)) {
                s.insert(all(t[r]));
                r--;
            }

            l >>= 1; r >>= 1;
        }
        return s.size();
    }
};

signed main() {
    boost; 

    ll n; cin >> n;

    vector<ll> a(n);
    for (ll &i : a) cin >> i;

    Tree st;
    st.init(n);
    st.build(a);
    int q; cin >> q;
    
    while (q--) {
        int l, r; 
        cin >> l >> r; l--; r--;
        cout << st.query(l,r) << '\n';
    }

    return 0;
}