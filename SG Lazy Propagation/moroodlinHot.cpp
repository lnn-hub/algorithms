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
        while (n < n_) n <<= 1;
        t.assign(2*n, 0);
    }
    void update(int pos, int u) {
        int p = pos + n;
        t[p] += u;
        
        for (p >>= 1; p; p >>= 1) {
            t[p] = t[p<<1] + t[p<<1|1];
        }
    }
    int query(int l, int r) {
        if (l > r) return 0;
        l += n; r += n;
        int res = 0;

        while (l <= r) {
            if (l & 1) res += t[l++];
            if (!(r & 1)) res += t[r--];
            l >>= 1; r >>= 1;
        }
        return res;
    }
};
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    vector<ll> arr(n);
    for (ll &a : arr) cin >> a;

    vector<ll> cord = arr;
    sort(all(cord));
    cord.erase(unique(all(cord)), cord.end());
    auto get = [&](ll x) {
        return lower_bound(all(cord), x) - cord.begin();
    };

    reverse(all(arr));
    int m = sz(cord);

    Tree st;
    st.init(m+1);

    vector<int> ans(n);
    for (int i = 0; i < n; i ++) {
        int v = get(arr[i]);
        ans[i] = st.query(v+1, m);
        st.update(v, 1);
    }

    for (int i = n-1; i >= 0; i --) {
        cout << ans[i] << " ";
    }
    return 0;
}