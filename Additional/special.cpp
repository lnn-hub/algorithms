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

    string s; cin >> s;
    int n = s.size();
    unordered_map<char,int> mp;
    int l = 0;
    int ans = 0;

    for (int i = 0; i < n; i ++) {
        mp[s[i]]++;

        while (mp.size() >= 3) {
            int val = mp[s[l]];
            bool ok = true;
            for (auto &p : mp) {
                if (val != p.second) {
                    ok = false;
                }
            }
            if (ok) ans++;
            else mp[s[l]]--;
            l++;
        }
    }

    cout << ans;
    return 0;
}
