#include <bits/stdc++.h>
#include <numeric>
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

const int N = 1e9 + 7;

void solve() {
    int n; 
    cin >> n;
    vector<int> a(n*n+1,0);

    for (int i = 0; i < n*n; i ++) {
        int val; cin >> val;
        ++a[val];
    }
    
    int cnt = *max_element(all(a));
    if (cnt > n*(n-1)) no;
    else yes;
}

signed main() {

    int t; cin >> t;
    while (t--) solve();

    return 0;
}