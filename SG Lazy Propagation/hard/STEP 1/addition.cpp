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
    vector<ll> t, lazy;

    void init(int n_) {
        n = 1;
        h = 0;
        while (n < n_) {
            n <<= 1;
            h++;
        }
        t.assign(2*n,0);
        lazy.assign(n,0);
    }
    void build(const vector<int>& a) {
        for (int i = 0; i < sz(a); i ++) t[n+i] = 0;
        for (int i = n-1; i > 0; i --) t[i] = t[i<<1] + t[i<<1|1];
    }
    void apply(int p, ll val, int k) {
        t[p] += val * k;
        if (p < n) lazy[p] += val;
    }
    void push(int p) {
        for (int s = h; s > 0; s --) {
            int i = p >> s;
            if (lazy[i] != 0) {
                apply(i << 1, lazy[i], 1 << (s - 1));
                apply(i << 1 | 1, lazy[i], 1 << (s - 1));
                lazy[i] = 0;
            }
        }
    }
    void build_up(int p) {
        int k = 2;
        while (p > 1) {
            p >>= 1;
            // int k = 1 << s;
            t[p] = (t[p<<1] + t[p<<1|1]) + lazy[p] * k;
            k <<= 1;
        }
    }
    void update(int l, int r, int val) {
        l += n; r += n;
        int left = l, right = r;

        push(left);
        push(right);

        int k = 1;
        while (l <= r) {
            if (l & 1) apply(l++, val, k);
            if (!(r & 1)) apply(r--, val, k);
            l >>= 1; r >>= 1; k <<= 1;
        }

        build_up(left);
        build_up(right);
    }
    ll query(int l, int r) {
        l += n; r += n;
        ll ans = 0;
        
        push(l);
        push(r);

        while(l <= r) {
            if (l & 1) ans += t[l++];
            if (!(r & 1)) ans += t[r--];
            l >>= 1; r >>= 1;
        }
        return ans;
    }
};
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m; cin >> n >> m;
    vector<int> arr(n,0);

    Tree st;
    st.init(n);
    st.build(arr);

    while (m--) {
        int type; cin >> type;

        if (type == 1) {
            int l, r, u; cin >> l >> r >> u;
            r--;

            st.update(l,r,u);
        } else if (type == 2) {
            int ind; cin >> ind;

            cout << st.query(ind,ind) << '\n';
        }
    }
    return 0;
}