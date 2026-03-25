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

signed main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> a(n);
    for (int& i : a) cin >> i;

    while (m--) {
        int con; cin >> con;
        int l, r; cin >> l >> r;
        l--; r--;

        if (con == 1) {
            
        } else if (con == 2) {

        }
    }
    
    return 0;
}