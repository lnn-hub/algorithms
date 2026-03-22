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
        if (i <= r) {
            int k = i - l;
            z[i] = min(r - i + 1, z[k]);
        }

        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
            z[i]++;
        }

        if (i + z[i] -1 > r) {
            l = i;
            r = i + z[i] - 1;
        }
    }

    return z;
}

int strStr(string h, string need) {
    int n = need.size();
    int ans = -1;

    string s = need + '$' + h;
    vector<int> res = z_algo(s);

    for (int i = n+1; i < (int)res.size(); i ++) {
        if (res[i] == n) {
            ans = i - (n + 1);
            break;
        }
    }

    return ans;
}

signed main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr);

    string haystack = "sadbutsad", needle = "sad";
    cout << strStr(haystack, needle) << '\n';

    return 0;
}