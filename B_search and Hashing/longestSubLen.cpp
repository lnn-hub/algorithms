#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

class Solution {
public:
    const int m1 = 1e9 + 7;
    const int m2 = 1e9 + 9;
    const ll P1 = 31, P2 = 37;

    vector<ll> h1, h2, p1, p2;
    int n;

    void build(string &s) {
        n = s.size();

        h1.assign(n + 1, 0);
        h2.assign(n + 1, 0);
        p1.assign(n + 1, 1);
        p2.assign(n + 1, 1);

        for (int i = 0; i < n; i++) {
            p1[i + 1] = (p1[i] * P1) % m1;
            p2[i + 1] = (p2[i] * P2) % m2;

            h1[i + 1] = (h1[i] * P1 + (s[i] - 'a' + 1)) % m1;
            h2[i + 1] = (h2[i] * P2 + (s[i] - 'a' + 1)) % m2;
        }
    }

    ll get_hash(int l, int r) { 
        ll x = (h1[r] - (h1[l] * p1[r - l]) % m1 + m1) % m1;
        ll y = (h2[r] - (h2[l] * p2[r - l]) % m2 + m2) % m2;
        return (x << 32) ^ y;
    }

    string longestDupSubstring(string s) {
        build(s);

        int l = 1, r = n - 1;
        string ans = "";

        while (l <= r) {
            int mid = (l + r) / 2;

            set<ll> st;   
            bool found = false;
            int idx = -1;

            for (int i = 0; i + mid <= n; i++) {
                ll h = get_hash(i, i + mid);

                if (st.count(h)) {
                    idx = i;
                    found = true;
                    break;
                }

                st.insert(h);
            }

            if (found) {
                ans = s.substr(idx, mid);
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }

        return ans;
    }
};