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

bool isPrefixString(string s, vector<string>& words) {
    string temp = "";

    for (auto& w : words) {
        temp += w;
        if (sz(temp) > sz(s)) break;
        
        vector<int> z = z_algo(temp + '#' + s);
        if (z[sz(temp)] == sz(temp)) return true;
    }
    return false;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin.tie(nullptr);

    string s = "iloveleetcode";
    vector<string> words = {"apples","i","love","leetcode"};
    cout << isPrefixString(s, words) << en;
    return 0;
}