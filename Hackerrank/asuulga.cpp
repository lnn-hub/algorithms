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

    int n, k, q;
    cin >> n >> k >> q;

    vector<int> arr(n);
    for (int &a : arr) cin >> a; 
    sort(all(arr));

    while (q--) {
        string s; int k;
        cin >> s >> k;

        if (s == "IH") {
            auto it = upper_bound(all(arr), k);
            cout << distance(it, arr.end()) << en;
        } else if (s == "BAGA") {
            auto it = lower_bound(all(arr), k);
            cout << distance(arr.begin(), it) << en;
        } else if (s == "TENTSUU") {
            auto it1 = upper_bound(all(arr), k);
            auto it2 = lower_bound(all(arr), k);
            cout << distance(it2, it1) << en;
        }
    }

    return 0;
}