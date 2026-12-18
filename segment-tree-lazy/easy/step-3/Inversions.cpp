#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;
const int INF = 1e9;

struct Tree {
    int n;
    vector<int> t;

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
    int query(int l, int r) {
        if (l > r) return 0;
        l += n; r += n;
        int res = 0;

        while (l <= r) {
            if (l & 1) res += t[l++];
            if (!(r & 1)) res += t[r--];
            l >>= 1;
            r >>= 1;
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
    for (int &i : arr) cin >> i;
    Tree st;
    st.init(n+1);

    vector<int> ans(n);
    for (int i = 0; i < n; i ++) {
        ans[i] = st.query(arr[i]+1, n);
        st.update(arr[i], 1);
    }
    for (int i : ans) cout << i << " ";
    return 0;
}