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

    ll n; cin >> n;
    multiset<int> mset;

    for (int i = 0; i < n; i ++) {
        int el; cin >> el;

        auto it = mset.upper_bound(el);
        if (it != mset.end()) {
            mset.erase(it);
        }

        mset.insert(el);
    }

    cout << (int)mset.size() << '\n';
    return 0;
}

