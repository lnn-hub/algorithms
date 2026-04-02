#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;

struct Tree {
    int n, h;
    vector<ll> t, lazy;

    void init(int n_) {
        n = 1;
        h = 0;
        while (n < n_) { n <<= 1; h++; };
        t.assign(2*n,0);
        lazy.assign(n,0);
    }
    void build(const vector<ll>& a) {
        for (int i = 0; i < sz(a); i ++) t[n+i] = a[i];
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
            t[p] = t[p<<1] + t[p<<1|1] + (lazy[p] * k);
            k <<= 1;
        }
    }
    void update(int l, int r, ll val) {
        l += n; r += n;
        int left = l, right = r;

        push(left); push(right);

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
        ll res = 0;

        push(l); 
        push(r);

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

    int n, q; cin >> n >> q;
    vector<ll> arr(n);
    for (ll& x : arr) cin >> x;

    Tree st;
    st.init(n);
    st.build(arr);

    while (q--) {
        int con; cin >> con;

        if (con == 1) {
            int a, b, k; cin >> a >> b >> k;
            a--; b--;

            st.update(a,b,k);
        } else if (con == 2) {
            int k; cin >> k;
            k--;

            cout << st.query(k,k) << '\n';
        }
    }

    return 0;
}