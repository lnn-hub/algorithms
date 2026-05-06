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
        l += n; r += n;
        int result = 0;

        while (l <= r) {
            if (l & 1) result += t[l++];
            if (!(r & 1)) result += t[r--];
            l >>= 1; r >>= 1;
        }
        return result;
    }
};
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    vector<int> nums(n);
    for (int &i : nums) cin >> i;

    vector<int> cord = nums;
    sort(cord.begin(), cord.end());
    cord.erase(unique(cord.begin(), cord.end()), cord.end());
    auto get = [&](int x) {
        return lower_bound(cord.begin(), cord.end(), x) - cord.begin();
    };

    int m = cord.size();
    Tree st;
    st.init(m+1);
    vector<int> ans;
    ans.reserve(n);

    for (int i = n-1; i >= 0; i --) {
        int v = get(nums[i]);
        ans.pb(st.query(v+1, m-1));
        st.update(v, 1);
    }

    for (int i = n-1; i >= 0; i --) cout << ans[i] << " ";
    return 0;
}
