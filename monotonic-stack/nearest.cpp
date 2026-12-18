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
    vector<int> arr(n);
    for (int &i : arr) cin >> i;
    
    vector<int> ans(n);
    stack<int> st;

    for (int i = n-1; i >= 0; i --) {
        while (!st.empty() && arr[st.top()] > arr[i]) {
            ans[st.top()] = i+1;
            st.pop();
        }
        // ans[i] = st.empty() ? 0 : st.top() + 1;
        st.push(i);
    }
    
    for (int i : ans) cout << i << " ";
    return 0;
}
