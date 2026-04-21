#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;
const int mod = 1e9 + 7;

struct Tree {
    int n;
    vector<ll> t;
    void init(int n_) {
        n = n_;
        t.assign(2*n, 0);
    }
    void update(int pos, ll u) {
        int p = pos + n;
        t[p] += u;

        for (p >>= 1; p; p >>= 1) {
            t[p] = (t[p<<1] + t[p<<1|1]) % mod;
        }
    }
    ll query(int l, int r) {
        l += n; r += n;
        ll res = 0;

        while (l <= r) {
            if (l & 1) res = (res + t[l++]) % mod;
            if (!(r & 1)) res = (res + t[r--]) % mod;
            l >>= 1; r >>= 1;
        }
        return res % mod;
    }
};
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
 
    int n; cin >> n;
 
    vector<int> arr(n);
    for (int &a : arr) cin >> a;
 
    vector<int> comp = arr;
    sort(all(comp));
    comp.erase(unique(all(comp)), comp.end());
    auto get = [&](int x) {
        return lower_bound(all(comp), x) - comp.begin();
    };
    int m = sz(comp);
 
    Tree st;
    st.init(m+1);
    ll ans = 0;
 
    for (int i = 0; i < n; i ++) {
        int v = get(arr[i]);
        ll temp = (st.query(0, v-1) + 1) % mod;
        st.update(v, temp);
        ans = (ans + temp) % mod;
    }
    cout << ans << en;
    return 0;
}