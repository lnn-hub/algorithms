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

signed main() {
    boost;

    string s; cin >> s;
    int n = (int)s.size();
    deque<char> sum1;
    deque<char> sum2;
    set<int> st;

    for (int i = 0; i < n-1; i ++) {
        sum1.push_back(s[i]);
        sum2.push_front(s[n-i-1]);

        if (sum1 == sum2) {
            st.insert(i+1);
        } 
    }

    for (int i : st) {
        cout << i << ' ';
    }
    cout << '\n';
    return 0;
}