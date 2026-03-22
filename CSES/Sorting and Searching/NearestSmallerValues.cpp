#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pb push_back
#define F first
#define S second
#define all(x) (x).begin(), (x).end()

const int MID = 1e5 + 7;

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); 

    ll n; cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i ++) cin >> a[i];

    for (int i=0; i<n; i++) {
        if (i==0) {
            cout << 0 << ' ';
            continue;
        }
        bool ok = true;
        for (int j=i; j>=0; j--) {
            if (a[i] > a[j]) {
                cout << j+1 << ' ';
                ok = false;
                break;
            }
        }

        if (ok) {
            cout << 0 << ' ';
        }
    } 
    return 0;
}