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
        t.assign(2*n,0);
    }
    void build(const vector<ll>& a) {
        for (ll i = 0; i < n; i++)
            t[n+i] = a[i];
        bool isOr = true;

        for (ll len = n; len > 1; len >>= 1) {
            for (ll i = len/2; i < len; i++) {
                if(isOr)
                    t[i] = t[i<<1] | t[i<<1|1];
                else
                    t[i] = t[i<<1] ^ t[i<<1|1];
            }
            isOr = !isOr;
        }
    }
    void update(int pos, ll val) {
        int p = n + pos;
        t[p] = val;
 
        bool ok = true;
        for (p >>= 1; p; p >>= 1) {
            if (ok) {
                t[p] = t[p << 1] | t[p << 1 | 1];
            } else {
                t[p] = t[p << 1] ^ t[p << 1 | 1];
                ok = true;
                continue;
            }
 
            ok = false;
        }
    }
};
 
signed main() {
    boost;
 
    int n, m; 
    cin >> n >> m;
    n = 1LL << n;
 
    vector<ll> a(n);
    for (ll &i : a) cin >> i;
 
    Tree st;
    st.init(n);
    st.build(a);
 
    while (m--) {
        int k; 
        ll u;
        cin >> k >> u; k--;
 
        st.update(k,u);
        cout << st.t[1] << '\n';
    }
    
    return 0;
}