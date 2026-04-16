#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;

struct Tree {
    int n;
    vector<ll> t;

    void init(int n_) {
        n = 1;
        while (n < n_) {
            n <<= 1;
        }
        t.assign(2*n, 0);
    }
    void build(const vector<ll>& a) {
        for (int i = 0; i < sz(a); i ++) t[i+n] = a[i];
        for (int i = n-1; i > 0; i --) t[i] = t[i<<1] + t[i<<1|1];
    }
    void update(int pos) {
        int p = pos + n;

        if (t[p] == 0) t[p] = 1;
        else t[p] = 0;
        
        for (p >>= 1; p; p >>= 1) t[p] = t[p<<1] + t[p<<1|1];
    }
    ll query(int k) {
        int v = 1;
        while (v < n) {
            int L = v << 1;
            if (t[L] >= k) v = L;
            else {
                k -= t[L];
                v = L|1;
            }
        }
        return v - n;
    }
};
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m; cin >> n >> m;
    vector<ll> arr(n);
    for (auto &a : arr) cin >> a;

    Tree st;
    st.init(n);
    st.build(arr);

    while (m--) {
        int type, k; 
        cin >> type >> k;

        if (type == 1) {
            st.update(k);
        } else if (type == 2) {
            cout << st.query(k + 1) << en;
        }
    }
    return 0;
}