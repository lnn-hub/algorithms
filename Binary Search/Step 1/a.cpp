#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, k; cin >> n >> k;
    vector<int> a(n);
    for (int &i : a) cin >> i;
    vector<int> b(k);
    for (int &i : b) {
        cin >> i;

        int l = 0, r = n-1; 
        bool ok = false;
        while (l <= r) {
            int mid = l + (r - l) / 2;

            if (a[mid] == i) {
                cout << "YES\n"; 
                ok = true;
                break;
            } else if (a[mid] > i) r = mid - 1;
            else l = mid + 1;
        }
        if (!ok) cout << "NO\n"; 
    }
    return 0;
}