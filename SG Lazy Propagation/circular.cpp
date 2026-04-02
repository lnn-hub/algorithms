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
    vector<int> t, lazy;

    void init(int n_) {
        h = 0;
        n = 1;
        while (n < n_) {
            n <<= 1;
            h++;
        }
        t.assign(2*n, INT_MAX);
        lazy.assign(n, 0);
    }
    void build(const vector<int>& a) {
        for (int i = 0; i < (int)a.size(); i++)
            t[n+i] = a[i];

        for (int i = a.size(); i < n; i++)
            t[n+i] = INT_MAX;

        for (int i = n-1; i > 0; i--)
            t[i] = min(t[i<<1], t[i<<1|1]);
    }
    void apply(int p, int val) {
        t[p] += val;
        if (p < n) lazy[p] += val;
    }
    void push(int p) {
        for (int s = h; s > 0; s --) {
            int i = p >> s;
            if (lazy[i] != 0) {
                apply(i << 1, lazy[i]);
                apply(i << 1 | 1, lazy[i]);
                lazy[i] = 0;
            }
        }
    }
    void build_up(int p) {
        int k = 2;
        while (p > 1) {
            p >>= 1;
            t[p] = min(t[p << 1], t[p << 1 | 1]);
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
            if (l & 1) apply(l++, val);
            if (!(r & 1)) apply(r--, val);
            k <<= 1; l >>= 1; r >>= 1;
        }

        build_up(left);
        build_up(right);
    }
    ll query(int l, int r) {
        int res = INT_MAX;
        l += n; r += n;

        push(l);
        push(r);

        while (l <= r) {
            if (l & 1) res = min(res, t[l++]);
            if (!(r & 1)) res = min(res, t[r--]);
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
    vector<int> arr(n);
    for (int& i : arr) cin >> i;
    int m; cin >> m;
    cin.ignore(); 

    Tree st;
    st.init(n);
    st.build(arr);

    while (m--) {
        string line;
        getline(cin, line);

        stringstream ss(line);
        vector<ll> v;
        ll x;

        while (ss >> x) v.pb(x);
            if (v.size() == 2) {
            int l = v[0];
            int r = v[1];
            if (l > r) {
                cout << min(st.query(l, n-1), st.query(0, r)) << '\n';
            } else {
                cout << st.query(l, r) << '\n';
            }
        } else if (v.size() == 3) {
            int l = v[0];
            int r = v[1];
            long long val = v[2];

            if (l > r) {
                st.update(l, n-1, val);
                st.update(0, r, val);
            } else {
                st.update(l, r, val);
            }
        }
    }

    return 0;
}