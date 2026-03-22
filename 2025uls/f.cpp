#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pb push_back
#define ff first
#define ss second
#define _ << " " <<
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define all(x) (x).begin(), (x).end()
#define boost ios::sync_with_stdio(false); cin.tie(nullptr)

const int MID = 1e5 + 7;

signed main() {
    boost;

    int n; cin >> n;

    vector<int> a(n);
    for (int i = 0; i < n; i ++) cin >> a[i];

    vector<int> res;
    res.reserve(n);

    for (int el : a) {
        auto it = lower_bound(all(res), el);

        if (it == res.end()) {
            res.pb(el);
        } else {
            *it = el;
            ++it;
            while (it != res.end()) {
                ++(*it);
                ++it;
            }
        }

        cout << (int)res.size() << ' ';
    }
    return 0;
}

