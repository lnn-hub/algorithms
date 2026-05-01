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
    void update(int pos, int u) {
        int p = pos + n;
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
struct Query {
    int l, r, id;
};
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, q; 
    cin >> n >> q;
    vector<int> a(n);
    for (int &i : a) cin >> i;

    vector<Query> qss(q);
    for (int i = 0; i < q; i ++) {
        cin >> qss[i].l >> qss[i].r;
        qss[i].r--;
        qss[i].id = i;
    }

    vector<int> cord = a;
    sort(cord.begin(), cord.end());
    cord.erase(unique(cord.begin(), cord.end()), cord.end());
    for (int i = 0; i < n; i ++) {
        a[i] = lower_bound(cord.begin(), cord.end(), a[i]) - cord.begin();
    }

    sort(qss.begin(), qss.end(), [&](Query x, Query y) {
        return x.r < y.r;
    });

    Tree st;
    st.init(n);

    vector<int> last_pos(cord.size(), -1);
    vector<int> ans(q);
    int curr_r = 0;

    for (int i = 0; i < q; i ++) {
        while (curr_r <= qss[i].r) {
            int val = a[curr_r];
            if (last_pos[val] != -1) {
                st.update(last_pos[val], -1);
            }

            st.update(curr_r, 1);
            last_pos[val] = curr_r;
            curr_r++;
        }
        ans[qss[i].id] = st.query(qss[i].l, qss[i].r);
    }
    for (int i = 0; i < q; i ++) cout << ans[i] << en;
    return 0;
}