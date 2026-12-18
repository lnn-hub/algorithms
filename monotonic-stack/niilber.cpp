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
    
    vector<int> minleft(n), minright(n);
    vector<int> maxleft(n), maxright(n);

    stack<int> st;

    // min left
    for (int i = 0; i < n; i ++) {
        while (!st.empty() && arr[st.top()] > arr[i]) {
            st.pop();
        }
        minleft[i] = st.empty() ? i + 1 : i - st.top();
        st.push(i);
    }

    while (!st.empty()) st.pop();

    // min right
    for (int i = n-1; i >= 0; i --) {
        while (!st.empty() && arr[st.top()] >= arr[i]) {
            st.pop();
        }
        minright[i] = st.empty() ? n - i : st.top() - i;
        st.push(i);
    }

    while (!st.empty()) st.pop();

    // max left
    for (int i = 0; i < n; i ++) {
        while (!st.empty() && arr[st.top()] < arr[i]) {
            st.pop();
        }
        maxleft[i] = st.empty() ? i + 1 : i - st.top();
        st.push(i);
    }

    while (!st.empty()) st.pop();

    // max right
    for (int i = n-1; i >= 0; i --) {
        while (!st.empty() && arr[st.top()] <= arr[i]) {
            st.pop();
        }
        maxright[i] = st.empty() ? n - i : st.top() - i;
        st.push(i);
    }

    ll total = 0;
    for (int i = 0; i < n; i ++) {
        ll mn = minleft[i] * minright[i] * arr[i];
        ll mx = maxright[i] * maxright[i] * arr[i];

        total += (mx - mn);
    }
    cout << total << en;
    return 0;
}
