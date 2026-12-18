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

    int n, x; cin >> n >> x;
    vector<int> arr(n);
    for (int &i : arr) cin >> i;

    int ans = 0;
    int sum = 0;
    int l = 0;

    for (int i = 0; i < n; i ++) {
        sum += arr[i];
        
        while (sum > x) {
            sum -= arr[l];
            l++;
        }
        if (sum == x) ans++;
    }

    cout << ans << en;
    return 0;
}
