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
            t[n+i] = 1;
        }
        for (int i = n-1; i > 0; i--) {
            t[i] = t[i<<1] + t[i<<1|1];
        }
    }
    void update(int pos, int val) {
        int p = pos + n;
        t[p] = val;

        for (p >>= 1; p; p >>= 1) {
            t[p] = t[p<<1] + t[p<<1|1];
        }
    }
    int query(int val) {
        int v = 1;

        while (v < n) {
            int L = v << 1;
            if (t[L] >= val) v = L;
            else {
                val -= t[v];
                v = L | 1;
            }
        }

        int res = v - n;
        update(res,0);
        return res;
    }
};

signed main() {
    boost;

    int n; cin >> n;
    vector<int> arr(n);
    for (int& i : arr) cin >> i;

    Tree st;
    st.init(n);
    st.build(arr);

    while (n--) {
        int ind; cin >> ind; 
        int ans = st.query(ind);
        cout << arr[ans] << " ";
    }

    cout << '\n';
    return 0;
}