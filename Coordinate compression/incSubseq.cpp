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
    int n; 
    vector<int> t;
    void init(int n_) {
        n = n_;
        t.assign(2*n, 0);
    }
    void update(int p, int u) {
        p += n;
        t[p] = max(t[p], u);

        for (p >>= 1; p; p >>=1) {
            t[p] = max(t[p<<1], t[p<<1|1]);
        }
    }
    int query(int l, int r) {
        l += n; r += n;
        int mx = 0;

        while (l <= r) {
            if (l & 1) mx = max(mx, t[l++]);
            if (!(r & 1)) mx = max(mx, t[r--]);
            l >>= 1; r >>= 1;
        }
        return mx;
    }
};
signed main() {
    ios_base::sync_with_stdio(false); 
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    vector<int> arr(n);
    for (int &a: arr) cin >> a;

    vector<int> comp = arr;
    sort(all(comp));
    comp.erase(unique(all(comp)), comp.end());
    auto get = [&](int x) {
        return lower_bound(all(comp), x) - comp.begin();
    };
    int m = sz(comp);

    Tree st;
    st.init(m+1);
    int ans = 0;

    for (int i = 0; i < n; i ++) {
        int v = get(arr[i]);

        int temp = st.query(0, v-1);
        int dp = temp + 1;
        
        st.update(v, dp);
        ans = max(ans, dp);
    }
    cout << ans << en;
    return 0;
}