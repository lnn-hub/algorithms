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

const int P1 = 31, P2 = 37;
const int m1 = 1e9 + 7, m2 = 1e9 + 9;

struct Hash {
    vector<ll> h1, h2, p1, p2;

    void build(string s) {
        int n = sz(s);
        h1.assign(n+1, 0);
        h2.assign(n+1, 0);
        p1.assign(n+1, 1);
        p2.assign(n+1, 1);

        for (int i = 0; i < n; i ++) {
            p1[i+1] = (p1[i] * P1 % m1);
            p2[i+1] = (p2[i] * P2 % m2);

            h1[i+1] = (h1[i] * P1 + (s[i]-'a'+1)) % m1;
            h2[i+1] = (h2[i] * P2 + (s[i]-'a'+1)) % m2; 
        }
    }
    ull get(int i, int j) {
        ll a = (h1[j+1] - (h1[i] * p1[j-i+1]) % m1 + m1) % m1;
        ll b = (h2[j+1] - (h2[i] * p2[j-i+1]) % m2 + m2) % m2;
        return ((ull)a << 32) | b;
    }
};
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    string s; cin >> s; 
    int n = sz(s);
    Hash hash;
    hash.build(s);

    int l = 1, r = n-1;;
    int st = 0, len = 0;

    while (l <= r) {
        int mid = l + (r - l) / 2;
        vector<ull> hashes;
        hashes.reserve(n-mid+1);
        
        for (int i = 0; i+mid-1 < n; i ++) {
            hashes.pb(hash.get(i, i+mid-1));
        }
        
        sort(all(hashes));
        bool ok = false;

        for (int i = 0; i+mid-1 < n; i ++) {
            ull temp = hash.get(i, i+mid-1);
            auto it1 = lower_bound(all(hashes), temp);
            auto it2 = upper_bound(all(hashes), temp);

            if (it2 - it1 >= 2) {
                if (mid > len) {
                    st = i;
                    len = mid;
                }
                ok = true;
                break;
            }
        }

        if (ok) l = mid+1;
        else r = mid-1;
    }
    if (len == 0) cout << -1 << en;
    else cout << s.substr(st, len) << en;
    return 0;
}