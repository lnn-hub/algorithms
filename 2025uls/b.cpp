#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pb push_back
#define ff first
#define ss second
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define all(x) (x).begin(), (x).end()

const int N = 1e9 + 7;

vector<int> a_algo(const string& s, int n) {
    return {};
}

signed main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr);

    int n; cin >> n;
    string s; cin >> s;

    int k = (n >> 1);

    for (int i = 0; i < k; i ++) {
        cout << s[i] << " ";
    }
    cout << '\n';
    for (int i = k; i < n; i ++) {
        cout << s[i] << " ";
    }

    cout << '\n';
    return 0;
}