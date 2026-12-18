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
    void build(const vector<ll>& a) {
        for (int i = 0; i < sz(a); i ++) t[n+i] = a[i];
        for (int i = n-1; i > 0; i --) t[i] = t[i<<1] + t[i<<1|1];
    }
    void apply(int p, int val, int k) {
        t[p] += val * k;
        if (p < n) lazy[p] += val;
    }
    void push(int p) {
        for (int s = p; s > 0; s --) {
            int i = p >> s;
            if (lazy[i] != 0) {
                int k = 1 << (s - 1);
                apply(i << 1, lazy[i], 1 - (s - 1));
                apply(i << 1 | 1, lazy[i], 1 - (s - 1));
                lazy[i] = 0;
            }
        }
    }
    void build_up(int p) {
        int k = 2;
        while (p > 1) {
            p >>= 1;
            t[p] = t[p<<1] + t[p<<1|1] + (lazy[p]*k);
            k <<= 1;
        }
    }
    void update(int l, int r, int val) {
        l += n; r += n;
        int left = l, right = r;

        push(left); push(right);

        int k = 1;
        while (l <= r) {
            if (l & 1) { apply(l++, val, k); val++; };
            if (!(r & 1)) { apply(r--, val, k); val++; };
            l >>= 1; r >>= 1; k <<= 1;
        }

        build_up(left); build_up(right);
    }
    ll query(int l, int r) {
        l += n; r += n;
        ll result = 0;

        push(l); push(r);

        while (l <= r) {
            if (l & 1) result += t[l++];
            if (!(r & 1)) result += t[r--];
            l >>= 1; r >>= 1;
        }
        return result;
    }
};

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, q; cin >> n >> q;
    vector<ll> arr(n);
    for (ll& i : arr) cin >> i;

    Tree st;
    st.init(n);
    st.build(arr);

    while (q--) {
        int k, a, b;
        cin >> k >> a >> b;
        a--; b--;

        if (k == 1) {
            st.update(a,b,1);
        } else if (k == 2) {
            cout << st.query(a,b) << en;
        }
    }
    return 0;
}