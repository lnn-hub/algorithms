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

const int mod = 1e9 + 7;

string removeKdigits(string num, int k) {
    stack<int> st;
    string ans = num;

    for (int i = 0; i < num.size(); i ++) {
        while (k > 0 && !st.empty() && num[st.top()] > num[i]) {
            ans[st.top()] = 'x';
            st.pop();
            --k;
        }
        st.push(i);
    }

    while (k > 0 && !st.empty()) {
        ans[st.top()] = 'x';
        st.pop();
        k--;
    }

    ans.erase(remove(ans.begin(), ans.end(), 'x'), ans.end());
    int i = 0;
    while (i < ans.size() && ans[i] == '0') i++;
    ans = ans.substr(i);
    return ans;
}

signed main() {
    boost;

    string num = "1432219";
    int k = 3;

    cout << removeKdigits(num, k) << '\n';
    return 0;
}

