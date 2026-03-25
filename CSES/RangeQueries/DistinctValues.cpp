#include <bits/stdc++.h>
using namespace std;

struct SegmentTree {
    int n;
    vector<int> tree;

    void init(int size) {
        n = 1;
        while (n < size) n *= 2;
        tree.assign(2 * n, 0);
    }

    void update(int pos, int val) {
        pos += n;
        tree[pos] = val;
        while (pos > 1) {
            pos /= 2;
            tree[pos] = tree[2*pos] + tree[2*pos + 1];
        }
    }

    int query(int l, int r) {
        l += n;
        r += n;
        int sum = 0;
        while (l <= r) {
            if (l % 2 == 1) sum += tree[l++];
            if (r % 2 == 0) sum += tree[r--];
            l /= 2;
            r /= 2;
        }
        return sum;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> a(n);
    int max_val = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        max_val = max(max_val, a[i]);
    }

    vector<vector<pair<int,int>>> queries(n);
    for (int i = 0; i < q; i++) {
        int l, r;
        cin >> l >> r;
        l--; r--;
        queries[r].push_back({l, i});
    }

    vector<int> answer(q);
    vector<int> last(max_val + 1, -1); 

    SegmentTree st;
    st.init(n);

    for (int i = 0; i < n; i++) {
        if (last[a[i]] != -1) st.update(last[a[i]], 0);
        st.update(i, 1);
        last[a[i]] = i;

        for (auto &q : queries[i]) {
            int l = q.first, idx = q.second;
            answer[idx] = st.query(l, i);
        }
    }

    for (int x : answer) cout << x << '\n';
}