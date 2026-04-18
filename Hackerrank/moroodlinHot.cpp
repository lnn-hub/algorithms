#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()

typedef long long ll;

struct Tree {
    int n;
    vector<ll> t;

    void init(int n_) {
        n = 1;
        while (n < n_) n <<= 1;
        t.assign(2*n, 0);
    }

    void update(int pos, int val) {
        int p = pos + n;
        t[p] += val;
        for (p >>= 1; p; p >>= 1) {
            t[p] = t[p<<1] + t[p<<1|1];
        }
    }

    ll query(int l, int r) {
        if (l > r) return 0;
        l += n; r += n;
        ll res = 0;

        while (l <= r) {
            if (l & 1) res += t[l++];
            if (!(r & 1)) res += t[r--];
            l >>= 1;
            r >>= 1;
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<ll> arr(n);
    for (auto &x : arr) cin >> x;

    vector<ll> comp = arr;
    sort(all(comp));
    comp.erase(unique(all(comp)), comp.end());

    auto get = [&](ll x) {
        return lower_bound(all(comp), x) - comp.begin();
    };

    int m = comp.size();
    reverse(all(arr));

    Tree st;
    st.init(m);

    vector<ll> ans(n);
    for (int i = 0; i < n; i++) {
        int v = get(arr[i]);
        ans[i] = st.query(v + 1, m-1);
        st.update(v, 1);
    }

    reverse(all(ans));
    for (ll x : ans) cout << x << " ";
    cout << "\n";

    return 0;
}