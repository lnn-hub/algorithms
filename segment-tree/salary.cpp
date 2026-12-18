#include <bits/stdc++.h>
using namespace std;

#define boost ios::sync_with_stdio(false); cin.tie(nullptr)

// Fenwick Tree (BIT) for point update, prefix sum query
struct BIT {
    int n;
    vector<int> t;
    void init(int n_) { n = n_; t.assign(n+1, 0); }
    void update(int i, int val) { for (; i <= n; i += i&-i) t[i] += val; }
    int query(int i) { int s = 0; for (; i > 0; i -= i&-i) s += t[i]; return s; }
    // count elements in [l, r]
    int query(int l, int r) { return query(r) - query(l-1); }
};

signed main() {
    boost;

    int n, q; cin >> n >> q;
    vector<int> arr(n);
    for (int& i : arr) cin >> i;

    // Read all queries first for coordinate compression
    vector<tuple<char,int,int>> queries(q);
    for (auto& [c, a, b] : queries) {
        cin >> c >> a >> b;
    }

    // Coordinate compression: collect all values
    vector<int> coords(arr.begin(), arr.end());
    for (auto& [c, a, b] : queries) {
        if (c == '!') coords.push_back(b);      // new salary value
        else { coords.push_back(a); coords.push_back(b); } // range bounds
    }
    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()), coords.end());

    // Map value -> compressed index (1-based)
    auto compress = [&](int v) {
        return (int)(lower_bound(coords.begin(), coords.end(), v) - coords.begin()) + 1;
    };

    int m = coords.size();
    BIT bit;
    bit.init(m);

    // Insert initial salaries
    for (int i = 0; i < n; i++) {
        bit.update(compress(arr[i]), 1);
    }

    // Process queries
    for (auto& [c, a, b] : queries) {
        if (c == '!') {
            int k = a; // employee index (1-based)
            int newSal = b;
            // Remove old salary, add new salary
            bit.update(compress(arr[k-1]), -1);
            arr[k-1] = newSal;
            bit.update(compress(arr[k-1]), 1);
        } else {
            // Count employees with salary in [a, b]
            // Need upper_bound for b: find largest compressed index <= b
            int lo = compress(a);
            // For b, we want all values <= b
            int hi = (int)(upper_bound(coords.begin(), coords.end(), b) - coords.begin());
            if (hi < lo) cout << 0 << '\n';
            else cout << bit.query(lo, hi) << '\n';
        }
    }

    return 0;
}