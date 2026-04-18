#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pb push_back
#define ff first
#define ss second
#define _ << " " <<
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define all(x) (x).begin(), (x).end()

const int N = 1e9 + 7;
const ll INF = (ll)4e18;

vector<int> z_algo(const string& s) {
    int n = s.size();
    vector<int> z(n);
    int l = 0, r = 0;

    for (int i = 1; i < n; i ++) {
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] - 1 > r) { l = i; r = i + z[i] - 1; }
    }
    return z;
}

string shortestPalindrome(string s) {
    string rev_s = s;
    reverse(rev_s.begin(), rev_s.end());
    string temp = s + "#" + rev_s;

    vector<int> z = z_algo(temp);
    int n = s.size();
    int longest_prefix = 0;

    for (int i = 0; i < temp.size(); i ++) {
        // cout << z[i] << " ";
        if (z[i] == temp.size() - i) {
            longest_prefix = z[i];
            break;
        }
    }

    string add = s.substr(longest_prefix);
    reverse(add.begin(), add.end());
    return add + s;
}

signed main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr);

    string s1 = "aacecaaa";
    cout << shortestPalindrome(s1) << '\n';
    string s2 = "abcd";
    cout << shortestPalindrome(s2) << '\n';

    return 0;
}