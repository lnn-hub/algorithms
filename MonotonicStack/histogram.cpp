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

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    vector<int> nums(n);
    for (int &i : nums) cin >> i;

    vector<int> left(n), right(n);
    stack<int> st;

    for (int i = 0; i < n; i ++) {
        while (!st.empty() && nums[st.top()] >= nums[i]) {
            st.pop();
        }
        left[i] = st.empty() ? -1 : st.top();
        st.push(i);
    }

    while (!st.empty()) st.pop();

    for (int i = n-1; i >= 0; i --) {
        while (!st.empty() && nums[st.top()] >= nums[i]) {
            st.pop();
        }
        right[i] = st.empty() ? n : st.top();
        st.push(i);
    }

    ll max_len = 0;
    for (int i = 0; i < n; i ++) {
        ll width = right[i] - left[i] - 1;
        max_len = max(max_len, nums[i] * width);
    }
    cout << max_len << en;
    return 0;
}
