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
#define boost ios::sync_with_stdio(false); cin.tie(nullptr)

const int MID = 1e5 + 7;

string minWindow(string s, string t) {
    if (s.size() < t.size()) swap(s,t);

    int n = s.size();
    int m = t.size();
    string ans = "";
    string dq = "";

    for (int i = 0; i < n; i ++) {
        ans += s[i];

        while (is_permutation(ans.begin(), ans.end(), t.begin())) {
            ans.erase(ans.begin());
        }
        cout << ans << '\n';
    }
    return ans;
}

signed main() {
    boost;

    string s = "ADOBECODEBANC"; 
    string t = "ABC";

    cout << minWindow(s,t) << '\n';
    return 0;
}

