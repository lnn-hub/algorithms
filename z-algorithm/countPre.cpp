#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;

vector<int> z_algo(const string& s) {
    int n = sz(s);
    vector<int> z(n);
    int l = 0, r = 0;

    for (int i = 1; i < n; i ++) {
        if (i <= r) z[i] = min(r-i+1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] - 1 > r) { l = i; r = i + z[i] - 1; }
    }
    return z;
}

int countPrefixes(vector<string>& words, string s) {
    int cnt = 0;

    for (string& w : words) {
        string temp = w + '#' + s;
        vector<int> z = z_algo(temp);

        if (z[sz(w)+1] == sz(w)) cnt++;
    }
    return cnt;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin.tie(nullptr);

    vector<string> words = {"a","b","c","ab","bc","abc"};
    string s = "abc";
    cout << countPrefixes(words, s) << en;
    return 0;
}