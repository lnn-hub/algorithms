#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define sz(x) ((int)(x).size())
int m;

struct Tree {
    int n;
    vector<int> t;

    void init(int n_) {
        n = n_;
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
// int get(const vector<int> &a, int x) {
//     vector<int> temp = a;
//     sort(temp.begin(), temp.end());
//     temp.erase(unique(temp.begin(), temp.end()), temp.end());
//     auto get_idx = [&](int x) {
//         auto it = lower_bound(temp.begin(), temp.end(), x) - temp.begin();
//         return it;
//     };
//     m = sz(temp);
//     return get_idx(x);
// }
signed main() {
    ios_base::sync_with_stdio(NULL);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> arr(n);
    for (int &a : arr) cin >> a;
    Tree st;
    st.init(41);

    while (q--) {
        int type, a, b;
        cin >> type >> a >> b;

        if (type == 1) {
            a--; b--;
            ll inv = 0;
            fill(st.t.begin(), st.t.end(), 0);
            for (int i = a; i <= b; i ++) {
                inv += st.query(arr[i] + 1, 40);
                st.update(arr[i], 1);
            }
            cout << inv << '\n';
        } else if (type == 2) {
            a--;
            arr[a] = b;
        }
    }
    return 0;
}