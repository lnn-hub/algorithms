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
    int n, h;
    vector<ll> t;

    void init(int n_) {
        n = 1; 
        while (n < n_) n <<= 1;
        t.assign(2*n, 0);
    }
    void build(const vector<ll>& a) {
        for (int i = 0; i < sz(a); i ++) t[n+i] = (i & 1) ? -a[i] : a[i];
        for (int i = n-1; i > 0; i --) t[i] = t[i<<1] + t[i<<1|1];
    }
    void update(int pos, ll u) {
        int p = pos + n;
        if (pos & 1) t[p] = -u;
        else t[p] = u;

        for (p >>= 1; p; p >>= 1) {
            t[p] = t[p<<1] + t[p<<1|1];
        }
    }
    ll query(int l, int r) {
        int temp = l;
        l += n; r += n;

        ll sum = 0;

        while (l <= r) {
            if (l & 1) sum += t[l++];
            if (!(r & 1)) sum += t[r--];
            l >>= 1; r >>= 1;
        }
        if (temp & 1) sum = -sum;
        return sum;
    }
};

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    vector<ll> arr(n);
    for (ll& i : arr) cin >> i;

    Tree st;
    st.init(n);
    st.build(arr);

    int m; cin >> m;
    while (m--) {
        int type, l, r;
        cin >> type >> l >> r;
        l--; 

        if (type == 0) {
            st.update(l, r);
        } else if (type == 1) {
            cout << st.query(l, r-1) << '\n';
        }
    }
    return 0;
}