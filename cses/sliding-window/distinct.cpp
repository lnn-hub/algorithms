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

const int N = 1e9 + 7;
const ll INF = (ll)4e18;

signed main() {
    boost;

    ll n, k;
    cin >> n >> k;

    vector<int> a(n);
    for (int i = 0; i < n; i ++) cin >> a[i];

    map<int, int> mp;
    ll j = 0;

    for (int i = 0; i < k; i ++) mp[a[i]]++;
    cout << mp.size() << ' ';

    for (int i = k; i < n; i ++) {
        mp[a[j]]--;
        if (mp[a[j]] == 0) mp.erase(a[j]);
        mp[a[i]]++;
        j++;

        cout << mp.size() << ' ';
    }

    cout << '\n';
    return 0;
}