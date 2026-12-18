#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;
const int mod = 1e9 + 7;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    int cnt = 0;

    while (n > 0) {
        int temp = n;
        int mx = INT_MIN;

        while (temp > 0) {
            int k = temp % 10;
            mx = max(mx, k);
            temp /= 10;
        }
        n -= mx;
        cnt++;
    }
    cout << cnt;
    return 0;
}