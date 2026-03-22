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

int countPrefixSuffixPairs(vector<string>& words) {
    int n = words.size();
    int ans = 0;

    for (int i = 0; i < n; i ++) {
        for (int j = i+1; j < n; j ++) {
            int szi = words[i].size();
            int szj = words[j].size();

            if (szi > szj) continue;

            string temp = words[i] + '$' + words[j];
            vector<int> z = z_algo(temp);

            bool pre = (z[szi + 1] >= szi);
            bool suf = z[temp.size() - szi] >= szi;
            
            if (pre && suf) ans ++;
        }
    }
    return ans;
}

signed main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr);

    vector<string> words = {"a","aba","ababa","aa"};
    cout << countPrefixSuffixPairs(words) << '\n';

    return 0;
}