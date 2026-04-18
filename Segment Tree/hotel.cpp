#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pb push_back
#define ff first
#define ss second
#define _ << " " <<
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define all(x) (x).begin(), (x).end()
#define boost ios::sync_with_stdio(false); cin.tie(nullptr)

const int mod = 1e9 + 7;

struct Tree {
    int n; 
    vector<int> t;

    void init(int n_) {
        n = 1; while (n < n_) n <<= 1;
        t.assign(2*n, 0);
    }
    void build(const vector<int>& a) {
        for (int i = 0; i < a.size(); i++) {
            t[n+i] = a[i];
        }
        for (int i = n-1; i > 0; i--) {
            t[i] = max(t[i<<1], t[i<<1|1]);
        }
    }
    void update(int pos, int val) {
        int p = pos;
        t[p] = val;

        for (p >>= 1; p; p >>= 1) {
            t[p] = max(t[p<<1], t[p<<1|1]);
        }
    }
    int query(int el) {
        int v = 1;
        if (t[v] < el) return 0;
    
        while (v < n) {
            int L = v << 1;
            if (t[L] >= el) v = L;
            else v = L | 1;
        }

        update(v,t[v]-el);
        return v-n+1;
    }
};

signed main() {
    boost;

    int n, m; cin >> n >> m;
    vector<int> arr(n);
    for (int& i : arr) cin >> i;

    Tree st;
    st.init(n);
    st.build(arr);

    while (m--) {
        int val; cin >> val;
        cout << st.query(val) << ' ';
    }
    cout << '\n';
    return 0;
}