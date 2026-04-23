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
    vector<int> res(n, 1);

    int m = p.size();
    for (int i = 0; i < m; i++) {
        int len = p[i]; 
        if (len == 0) continue;

        int r = (i + len - 2) / 2; 
        res[r] = max(res[r], len);
    }

    for (int i = n - 2; i >= 0; i--) {
        res[i] = max(res[i], res[i+1] - 2);
    }

    for (int i = 0; i < n; i++) {
        cout << res[i] << (i == n - 1 ? "" : " ");
    }
    cout << endl;

    return 0;
}