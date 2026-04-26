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
    string res = "#";
    for (char c : s) {
        res += c;
        res += '#';
    }
    return res;
}
string manacher(string s) {
    if (s.empty()) return "";
    string t = prepare(s);
    int n = t.size();
    vector<int> p(n, 0);
    int c = 0, r = 0;

    for (int i = 0; i < n; i++) {
        int mirror = 2 * c - i;
        if (i < r) p[i] = min(p[mirror], r - i);
        while (i + 1 + p[i] < n && i - 1 - p[i] >= 0 && t[i + 1 + p[i]] == t[i - 1 - p[i]]) {
            p[i]++;
        }
        if (i + p[i] > r) {
            c = i;
            r = i + p[i];
        }
    }

    int max_len = 0;
    int start_pos = 0;

    for (int i = 0; i < n; i++) {
        int cur_len = p[i];
        int left_idx = (i - cur_len) / 2;
        int right_idx = left_idx + cur_len - 1;

        // urdaasa esvel ardaasa ehelsen pal avna
        if (left_idx == 0 || right_idx == s.size() - 1) {
            if (cur_len > max_len) {
                max_len = cur_len;
                start_pos = left_idx;
            }
        }
    }
    return s.substr(start_pos, max_len);
}
void solve() {
    string s; cin >> s;

    if (s.size() == 1) {
        cout << s << en;
        return;
    }

    int n = s.size();
    string pre = "", suf = "";
    int l = 0, r = s.size()-1;

    while (l < r) {
        if (s[l] == s[r]) {
            pre += s[l];
            suf += s[r];

            l++; r--;
        } else {
            break;
        }
    }
    if (suf != "") reverse(all(suf));

    string middle = s.substr(l, r-l+1);
    string res = manacher(middle);

    cout << (pre + res + suf) << en;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t; cin >> t;
    while (t--) solve();

    return 0;
}