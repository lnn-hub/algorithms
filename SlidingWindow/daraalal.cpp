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

    int t; cin >> t;
    while (t--) {
        int n, k; cin >> n >> k;
        int max_len = 0;
        unordered_map<int,int> mp;
        mp.reserve(n);
        vector<int> a(n);
        int j = 0;

        for (int i = 0; i < n; i ++) {
            cin >> a[i];
            mp[a[i]]++;

            while (mp[a[i]] > k) {
                mp[a[j]]--;
                j++;
            } 
            max_len = max(max_len, i-j+1);
        }
        cout << max_len << en;
    }
    return 0;
}