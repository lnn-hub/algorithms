#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pb push_back
#define ff first
#define ss second
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define all(x) (x).begin(), (x).end()

const int MOD = 1e9 + 7;

bool isSub(const string& a, const string& b) {
    int i = 0, j = 0;

    while (i < a.size() && j < b.size()) {
        if (a[i] == b[j]) {
            i ++; j++;
        } else {
            j++;
        }
    }
    return i == (int)a.size();
}

signed main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr);

    int n, k; 
    cin >> n >> k;

    vector<vector<string>> arr(n, vector<string>(k));

    for (int i = 0; i < n; i ++) {
        for (int j = 0; j < k; j ++) {
            cin >> arr[i][j];
        }
    }

    vector<vector<int>> dp(n, vector<int>(k));
    for (int j = 0; j < k; j ++) dp[0][j] = 1;
    
    for (int i = 1; i < n; i ++) {
        for (int j = 0; j < k; j ++) {
            for (int k_ind = 0; k_ind < k; k_ind ++) {
                if (isSub(arr[i-1][k_ind], arr[i][j])) {
                    dp[i][j] = (dp[i][j] + dp[i-1][k_ind]) % MOD;
                }
            }
        }
    }

    ll ans = 0;
    for (int j = 0; j < k; j ++) {
        ans = (ans + dp[n-1][j]) % MOD;
    }

    cout << ans << '\n';
    return 0;  
}