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

const int MOD = 1e9 + 7;

int maxDigit(int n) {
    vector<int> res;

    while (n > 0) {
        res.pb(n % 10);
        n /= 10;
    }

    return *max_element(all(res));
}

signed main() {
    boost;

    int n; cin >> n;
    int cnt = 0;

    while (n != 0) {
        int temp = maxDigit(n);
        n -= temp;
        cnt ++;
    }

    cout << cnt << '\n';
    return 0;
}