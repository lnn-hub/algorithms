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
    for (int i = 0; i < n; i ++) {
        cin >> a[i];
    }

    vector<int> result;
    vector<int> sorted;
    result.reserve(n);
    sorted.reserve(n);

    for (int i = n-1; i >= 0; i --) {
        auto it = lower_bound(all(sorted), a[i]);
        int cnt = it - sorted.begin();
        cout << a[i] << " : " << cnt << "\n";
        result.pb(cnt);

        sorted.insert(it, a[i]);
    }
    cout << '\n';
    reverse(all(result));

    for (int i = 0; i < (int)result.size(); i ++) {
        cout << result[i] << ' ';
    }

    cout << '\n';
    return 0;
} // 4 5 2 6 1