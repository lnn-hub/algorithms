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
        while (i + z[i] < n && s[z[i]] == s[i+z[i]]) z[i]++;
        if (i + z[i] - 1 > r) { l = i; r = i + z[i] - 1; };
    }
    return z;
}

vector<string> stringMatching(vector<string>& words) {
    int n = words.size();
    vector<string> ans;
    
    for (int i = 0; i < n; i ++) {
        string f = words[i];
        int sz = f.size();
        bool ok = true;

        for (int j = 0; j < n; j ++) {
            if (i == j) continue;

            string temp = f + '#' + words[j];
            vector<int> z = z_algo(temp);

            for (int k = sz+1; k < temp.size(); k ++) {
                if (z[k] == sz) {
                    ans.pb(f);
                    ok = false;
                    break;
                }
            }
            if (!ok) break;
        }
    }
    return ans;
}

signed main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr);

    vector<string> words = {"leetcoder","leetcode","od","hamlet","am"};
    vector<string> res = stringMatching(words);
    for (auto &s : res) cout << s << " ";
    cout << endl;

    return 0;
}