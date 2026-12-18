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

    vector<int> sorted;
    sorted.reserve(n);

    for (int i = 0; i < n; i ++) {
        auto it = lower_bound(sorted.begin(), sorted.end(), arr[i], greater<int>());
        if (it == sorted.end()) sorted.pb(arr[i]);
        else *it = arr[i];
    }
    cout << sz(sorted) << en;
    return 0;
}
