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

const int N = 1e9 + 7;
const ll INF = (ll)4e18;

signed main() {
    boost;

    ll n, k;
    cin >> n >> k;

    vector<int> a(n);
    for (int &i : a) cin >> i;

    multiset<int> st;
    vector<int> medians;
    medians.reserve(n-k+1);
    
    for (int i = 0; i < k; i ++) {
        st.insert(a[i]);
    }

    auto mid = next(st.begin(), (k-1) / 2);

    for (int i = k; i <= n; i ++) {
        medians.pb(*mid);

        if (i == n) break;

        st.insert(a[i]);
        if (a[i] < *mid) mid--;

        if (a[i-k] <= *mid) mid++;
        st.erase(st.find(a[i-k]));
    }

    for (int i = 0; i <= n - k; i++) {
        ll cost = 0;
        for (int j = i; j < i + k; j++) {
            cost += abs(a[j] - medians[i]);
        }
        cout << cost << " ";
    }

    cout << '\n';
    return 0;
}