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
    vector<int> t;
    vector<int> add, assign;
    vector<bool> check_add, check_assign;

    void init(int n_) {
        n = 1;
        h = 0;
        while (n < n_) {
            n <<= 1;
            h++;
        }
        t.assign(2*n, 0);
        add.assign(n, 0);
        assign.assign(n, 0);
        check_add.assign(n, false);
        check_assign.assign(n, false);
    }
    void build(const vector<int>& a) {
        for (int i = 0; i < sz(a); i++) t[i+n]= a[i];
        for (int i = n-1; i > 0; i --) t[i] = t[i<<1] + t[i<<1|1];
    }
    void apply_add(int p, int val, int k) {
        t[p] += val * k;
        if (p < n) { add[p] += val; check_add[p] = true; };
    }
    void apply_assign(int p, int val, int k) {
        t[p] = val * k;
        if (p < n) { assign[p] = val; check_assign[p] = true; };
    }
    void push(int p) {
        for (int s = h; s > 0; s--) {
            int i = p >> s;
            if (check_assign[i]) {
                apply_assign(i<<1, assign[i], 1 << (s - 1));
                apply_assign(i<<1|1, assign[i], 1 << (s - 1));
                assign[i] = 0;
                check_assign[i] = false;
            }
            int j = p >> s;
            if (check_add[j]) {
                apply_add(j<<1, add[j], 1 << (s - 1));
                apply_add(j<<1|1, add[j], 1 << (s - 1));
                add[j] = 0;
                check_add[j] = false;
            }
        }
    }
    void build_add(int p) {
        int k = 2;
        while (p > 1) {
            p >>= 1;
            t[p] = t[p<<1] + t[p<<1|1] + (add[p] * k);
            k <<= 1;
        }
    }
    void build_assign(int p) {
        int k = 2;
        while (p > 1) {
            p >>= 1;
            if (check_assign[p]) t[p] = assign[p] * k;
            else t[p] = t[p<<1] + t[p<<1|1];
            k <<= 1;
        }
    }
    void update(int l, int r, int u, bool condition) {
        l += n; r += n;
        int left = l, right = r;

        push(left);
        push(right);

        int k = 1;
        if (!condition) {
            while (l <= r) {
                if (l & 1) apply_assign(l++, u, k);
                if (!(r & 1)) apply_assign(r--, u, k);
                l >>= 1; r >>= 1; k <<= 1;
            }
        } else {
            while (l <= r) {
                if (l & 1) apply_add(l++, u, k);
                if (!(r & 1)) apply_add(r--, u, k);
                l >>= 1; r >>= 1; k <<= 1;
            }
        }

        build_add(left);
        build_add(right);
        build_assign(left);
        build_assign(right);
    }
    ll query(int l, int r) {
        l += n; r += n;
        ll sum = 0;

        push(l);
        push(r);

        while (l <= r) {
            if (l & 1) sum += t[l++];
            if (!(r & 1)) sum += t[r--];
            l >>= 1; r >>= 1;
        }
        return sum;
    } 
};

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m; cin >> n >> m;
    vector<int> arr(n);

    Tree st;
    st.init(n);
    st.build(arr);

    int cnt = 0;

    while (m--) {
        int type; cin >> type;

        if (type == 1) {
            int l, r, u;
            cin >> l >> r >> u;
            st.update(l,r-1,u, true);
        } else if (type == 2) {
            int l, r, u;
            cin >> l >> r >> u;
            st.update(l, r-1, u, false);
        } else if (type == 3) {
            int l, r; cin >> l >> r;
            cout << st.query(l, r-1) << '\n';
        }
    }
    return 0;
}