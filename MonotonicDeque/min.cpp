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

signed main() {
    boost;

    ll n, k; 
    cin >> n >> k;

    int x, a, b, c;
    cin >> x >> a >> b >> c;

    vector<ll> arr(n);
    arr[0] = x;
    for (int i = 1; i < n; i ++) {
        arr[i] = (a * arr[i-1] + b) % c;
    }

    ll ans = 0;
    deque<ll> dq;

    for (int i = 0; i < n; i ++) {
        while (!dq.empty() && arr[dq.back()] > arr[i]) 
            dq.pop_back();
        dq.push_back(i);

        if (!dq.empty() && dq.front() <= i - k) dq.pop_front();
        if (i >= k -1) ans ^= arr[dq.front()];
    }

    cout << ans << '\n';
    return 0;
}

