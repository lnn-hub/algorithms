#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Lazy {
    int n, h;
    vector<ll> t, lazy;

    void init(int n_) {
        n = 1;
        h = 0;
        while (n < n_) {
            n <<= 1;
            h++;
        }
        t.assign(2 * n, 0);
        lazy.assign(n, 0);
    }

    void build(const vector<int>& a) {
        for (int i = 0; i < (int)a.size(); i++) t[n + i] = a[i];
        for (int i = n - 1; i > 0; i--) t[i] = t[i << 1] + t[i << 1 | 1];
    }

    void apply(int p, ll value, int k) {
        t[p] += value * k;
        if (p < n) lazy[p] += value;
    }

    void push(int p) {
        for (int s = h; s > 0; s--) {
            int i = p >> s;
            if (lazy[i] != 0) {
                apply(i << 1, lazy[i], 1 << (s - 1));
                apply(i << 1 | 1, lazy[i], 1 << (s - 1));
                lazy[i] = 0;
            }
        }
    }

    void build_up(int p) {
        int s = 1;
        while (p > 1) {
            p >>= 1;
            int k = 1 << s;
            t[p] = t[p << 1] + t[p << 1 | 1] + lazy[p] * k;
            s++;
        }
    }

    void update(int l, int r, ll val) {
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
        ll res = 0;
        l += n; r += n;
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

    vector<int> a = {1, 2, 3, 4, 5};
    Lazy st;
    st.init((int)a.size());
    st.build(a);

    cout << st.query(0, 4) << "\n";
    st.update(1, 3, 10);
    cout << st.query(0, 4) << "\n";
    cout << st.query(1, 1) << "\n";

    return 0;
}