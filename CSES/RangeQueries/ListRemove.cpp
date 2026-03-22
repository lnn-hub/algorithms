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
    vector<ll> t;

    void init(int n_) {
        n = 1;
        while (n < n_) n <<= 1;
        t.assign(2*n, 0);
    }

    void build(const vector<ll>& a) {
        for (int i = 0; i < (int)a.size(); i ++) {
            t[n+i] = 1;
        }
        for (int i = n-1; i >= 1; i --) {
            int L = i << 1;
            int R = i << 1 | 1;
            t[i] = t[L] + t[R];
        }
    }

    void update(int pos, ll val) {
        int p = pos + n;
        t[p] = val;

        for (p >>= 1; p; p >>= 1) {
            int L = p << 1;
            int R = p << 1 | 1;
            t[p] = t[L] + t[R];
        }
    }

    int getValue(int k) {
        int v = 1;
        while (v < n) {
            int L = v << 1;
            if (t[L] >= k) v = L;
            else {
                k -= t[L];
                v = L | 1;
            }
        }
        return v - n;
    }
};

signed main() {
    boost;

    ll n; cin >> n;
    vector<ll> a(n);

    for (int i = 0; i < n; i ++) {
        cin >> a[i];
    }   

    SegTree st;
    st.init(n);
    st.build(a);

    for (int i = 0; i < n; i ++) {
        ll pos; 
        cin >> pos;
        int idx = st.getValue(pos);
        cout << a[idx] << ' ';
        st.update(idx, 0);
    }

    cout << '\n';
    return 0;
}