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

int repeatedStringMatch(string a, string b) {
    int n = a.size();
    int m = b.size();
    int rep = (m + n - 1) / n;
    string s = "";
    string temp = b + '#';

    for (int i = 0; i < rep; i ++) s += a;
    for (int i = 0; i < 2; i ++) {
        temp += s;
        vector<int> z = z_algo(temp);

        for (int j = m+1; j < temp.size(); j ++) {
            if (z[j] >= m) {
                return rep + j;
            }
        }
    }
    return -1;
}

signed main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr);

    string a = "a", b = "aa";
    cout << repeatedStringMatch(a,b) << '\n';

    return 0;
}