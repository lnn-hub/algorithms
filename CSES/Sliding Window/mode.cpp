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
    for (int &i : a) cin >> i;

    ll ans = 0, cnt = 0;
    map<ll,ll> mp;
    for (int i = 0; i < k; i ++) {
        mp[a[i]]++;
        if (cnt < mp[a[i]] || cnt == mp[a[i]] && a[i] < ans) {
            cnt = mp[a[i]];
            ans = a[i];
        }
    }
    cout << ans << ' ';

    int j = 0;
    for (ll i = k; i < n; i ++) {
        mp[a[j]]--;
        if (mp[a[j]] == 0) mp.erase(a[j]);
        mp[a[i]]++;
        j++;

        ans = 0, cnt = 0;
        for (auto p : mp) {
            if (p.ss > cnt || p.ss == cnt && p.ff < ans) {
                cnt = p.ss;
                ans = p.ff;
            } 
        }
        cout << ans << ' ';
    }

    cout << '\n';
    return 0;
}