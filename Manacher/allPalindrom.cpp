#include <bits/stdc++.h>
using namespace std;

string prepare(string s) {
    string t = "#";
    for (char c : s) {
        t += c;
        t += '#';
    }
    return t;
}

vector<int> manacher(string s) {
    string t = prepare(s);
    int n = t.size();
    vector<int> p(n, 0);

    int c = 0, r = 0;
    for (int i = 0; i < n; i++) {
        int mirror = 2*c - i;
        if (i < r)
            p[i] = min(r - i, p[mirror]);

        while (i-1-p[i] >= 0 && i+1+p[i] < n &&
               t[i-1-p[i]] == t[i+1+p[i]])
            p[i]++;

        if (i + p[i] > r) {
            c = i;
            r = i + p[i];
        }
    }
    return p;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s; cin >> s;
    int n = s.size();

    vector<int> p = manacher(s);
    vector<int> res(n, 0);

    for (int i = 0; i < p.size(); i ++) {
        if (p[i] == 0) continue;

        int last_idx = (i + p[i] - 2) / 2;
        res[last_idx] = max(res[last_idx], p[i]);
    }
    for (int i = n-1; i > 0; i --) {
        res[i-1] = max(res[i-1], res[i] - 2);
    }
    for (int i = 0; i < n; i ++) {
        cout << res[i] << " ";
    }
    return 0;
}