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
    vector<ll> t;

    void init(int n_) {
        n = 1;
        while (n < n_) n <<= 1;
        t.assign(2*n, 0);
    }
    void build(const vector<ll>& a) {
        for (int i = 0; i < (int)a.size(); i ++) {
            t[n + i] = a[i]; 
        }
        for (int i = n-1; i >= 1; i --) {
            int L = i << 1;
            int R = i << 1 | 1;
            t[i] = max(t[L], t[R]);
        }
    }
    void update(int pos, ll val) {
        int p = pos + n;
        t[p] = val;
        for (p >>= 1; p; p >>= 1) {
            int L = p << 1;
            int R = p << 1 | 1;
            t[p] = max(t[L], t[R]);
        }
    }
    int findFirst(ll val) {
        if (t[1] < val) return 0;

        int v = 1;
        while (v < n) {
            int L = v << 1;
            if (t[L] >= val) v = L;
            else v = L | 1;
        }

        int idx = v - n;
        update(idx, t[v] - val);
        return idx + 1;
    }
}; 

signed main() {
    boost;

    ll n, m; 
    cin >> n >> m;
    vector<ll> hotels(n);
    
    for (int i = 0; i < n; i ++) {
        cin >> hotels[i];
    }

    SegTree st;
    st.init(n);
    st.build(hotels);

    while (m--) {
        int need; cin >> need;
        cout << st.findFirst(need) << ' ';
    }

    cout << '\n';
    return 0;
}