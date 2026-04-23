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

string prepare(string s) {
    string temp = "#";
    for (char c : s) {
        temp += c;
        temp += '#';
    }
    return temp;
}
string manacher(string s) {
    string t = prepare(s);
    int n = sz(t);
    vector<int> p(n, 0);
    int c = 0; 
    int r = 0;

    for (int i = 0; i < n; i ++) {
        int mirror = 2 * c - i;

        if (i < r) {
            p[i] = min(r-i, p[mirror]);
        }

        while (i+1+p[i]<n && i-1-p[i]>=0 && t[i+1+p[i]] == t[i-1-p[i]]) {
            p[i]++;
        }

        if (i + p[i] > r) {
            r = i+p[i];
            c = i;
        }
    }

    int max_len = 0;
    int center_idx = 0;
    for (int i = 0; i < n; i ++) {
        if (p[i] > max_len) {
            max_len = p[i];
            center_idx = i;
        }
    }
    return s.substr((center_idx - max_len) / 2, max_len);
} 
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    string s; cin >> s;
    cout << manacher(s) << en;

    // kit
    return 0;
}