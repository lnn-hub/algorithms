#include <bits/stdc++.h>
using namespace std;

const int MOD = 95542721;
typedef long long ll;

struct Tree {
    int n;
    vector<ll> t;

    void init(int n_) {
        n = 1;
        while (n < n_) n <<= 1;
        t.assign(2 * n, 0);
    }

    void build(const vector<ll>& a) {
        for (int i = 0; i < (int)a.size(); i++)
            t[n + i] = a[i] % MOD;
        for (int i = n - 1; i > 0; i--)
            t[i] = (t[i << 1] + t[i << 1 | 1]) % MOD;
    }
 
    // Leaf-г куб болгоод дээш нийлбэр шинэчил
    void update_leaf(int pos) {
        // pos: leaf index (n + original_index)
        t[pos] = (t[pos] % MOD * (t[pos] % MOD) % MOD) * (t[pos] % MOD) % MOD;
        int p = pos >> 1;
        while (p >= 1) {
            t[p] = (t[p << 1] + t[p << 1 | 1]) % MOD;
            p >>= 1;
        }
    }

    void update(int l, int r) {
        // l, r: 0-indexed
        for (int i = l; i <= r; i++)
            update_leaf(n + i);
    }

    ll query(int l, int r) {
        ll res = 0;
        l += n; r += n;
        while (l <= r) {
            if (l & 1) res = (res + t[l++]) % MOD;
            if (!(r & 1)) res = (res + t[r--]) % MOD;
            l >>= 1; r >>= 1;
        }
        return res;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    vector<ll> arr(n);
    for (auto& i : arr) cin >> i;

    Tree st;
    st.init(n);
    st.build(arr);

    int q; cin >> q;
    while (q--) {
        int con, l, r;
        cin >> con >> l >> r;
        l--; r--;

        if (con == 1) {
            cout << st.query(l, r) << '\n';
        } else {
            st.update(l, r);
        }
    }
    return 0;
}
