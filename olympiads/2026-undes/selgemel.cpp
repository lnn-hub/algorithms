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

    int n, m; cin >> n >> m;
    vector<int> arr(n);
    for (int &i : arr) cin >> i;

    vector<int>temp = arr;
    int ans = 0;
    sort(all(arr));

    do {
        ans ++;
        if (temp == arr) break;
    } while (next_permutation(all(arr)));

    cout << ans << en;
    return 0;
}
