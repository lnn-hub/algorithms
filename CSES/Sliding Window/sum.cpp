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

const int MID = 1e5 + 7;

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); 

    int n, k;
    cin >> n >> k;

    int x, a, b, c;
    cin >> x >> a >> b >> c;

    vector<ll> arr(n);
    arr[0] = x;

    for (int i = 1; i < n; i ++) {
        arr[i] = (a * arr[i-1] + b) % c;
    }

    ll sum = 0;

    for (int i = 0; i < k; i ++) {
        sum += arr[i];
    }

    ll res = sum; 
    int j = 0;

    for (int i = k; i < n; i ++) {
        sum -= arr[j];
        sum += arr[i];

        j++;
        res ^= sum;
    }

    cout << res << '\n';
    return 0;
}