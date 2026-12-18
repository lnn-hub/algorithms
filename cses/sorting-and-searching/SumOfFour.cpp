#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pb push_back
#define F first
#define S second
#define all(x) (x).begin(), (x).end()
#define nl '\n'

const int MID = 1e5 + 7;

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); 

    int n, x;
    cin >> n >> x;

    vector<pair<int, int>> a(n);
    for (int i = 0; i < n; i ++) {
        cin >> a[i].F;
        a[i].S = i+1;
    }

    sort(all(a));

    for (int i = 0; i < n; i ++) {
        for (int j = i+1; j < n; j ++) {
            int r = n-1;
            int l = 0; 
            if (j+1 < n) l = j+1;
            else continue;

            while (l < r) {
                int target = a[i].F + a[j].F + a[l].F + a[r].F;

                if (target == x) {
                    cout << a[i].S << " " << a[j].S << " " << a[l].S << " " << a[r].S << nl;
                    return 0;
                } else if (target < x) {
                    l++;
                } else {
                    r--;
                }
            }
        }
    }

    cout << "IMPOSSIBLE" << nl;
    return 0;
}