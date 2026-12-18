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

    int n; cin >> n;
    vector<int> nums(n);
    for (int &i : nums) cin >> i;

    map<int,ll> mp;
    int j = 0;
    ll cnt = 0;

    for (int i = 0; i < n; i ++) {
        mp[nums[i]]++;

        while (mp[nums[i]] > 1) {
            mp[nums[j]]--;
            j++;
        }

        cnt += (i - j + 1);
    }
    cout << cnt;
    return 0;
}
