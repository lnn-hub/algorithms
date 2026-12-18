#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;
typedef unsigned long long ull;

struct Tree {
    int n;
    vector<int> t;

    void init(int n_) {
        n = 1; 
        while (n < n_) n <<= 1;
        t.assign(2*n, 0);
    }
    void update(int p, int u) {
        p += n;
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
    vector<int> a(n);
    for (int &i : a) cin >> i;

    vector<int> cord = a;
    sort(cord.begin(), cord.end());
    cord.erase(unique(cord.begin(), cord.end()), cord.end());
    auto get = [&](int x) {
        return lower_bound(cord.begin(), cord.end(), x) - cord.begin();
    };

    reverse(all(a));
    int m = cord.size();
    Tree st;
    st.init(m+1);

    vector<int> ans(n);
    for (int i = 0; i < n; i ++) {
        int k = get(a[i]);
        ans[i] =  st.query(k+1, m);
        st.update(k, 1);
    }

    for (int i = n-1; i >= 0; i --) cout << ans[i] << " ";
    return 0;
}