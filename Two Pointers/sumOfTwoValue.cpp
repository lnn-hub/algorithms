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
    vector<pair<int,int>> a(n);
    for (int i = 0; i < n; i ++) {
        cin >> a[i].fi;
        a[i].se = i+1;
    }

    sort(a.begin(), a.end());
    int l = 0, r = n-1;

    while (l < r) {
        int sum = a[l].fi + a[r].fi;

        if (sum == x) {
            cout << a[l].se << " " << a[r].se << en;
            return 0;
        } else if (sum > x) {
            r--;
        } else {
            l++;
        }
    }

    cout << "IMPOSSIBLE\n";
    return 0;
}