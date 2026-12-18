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

int lexo(string s) {
    int n = s.size();
    int i = 0, j = 1, k = 0;

    while (i < n && j < n && k < n) {
        char a = s[(i+k) % n];
        char b = s[(j+k) % n];

        if (a == b) {
            k++;
            continue;
        }

        if (a > b) {
            i = i + k + 1;
            if (i == j) i++;
        } else {
            j = j + k + 1;
            if (i == j) j++;
        }

        k = 0;
    }
    return min(i, j);
}
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    string s; cin >> s;
    int n = s.size();
    int start = lexo(s);

    for (int i = 0; i < n; i ++) {
        cout << s[(start+i) % n];
    }
    cout << en;
    return 0;
}