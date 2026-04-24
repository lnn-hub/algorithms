#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    vector<int> a = {1,2,2,3};
    int mask = 0;

    for (int i : a) {
        mask |= (1 << i);  // element buriig bit bolgood nemne
    }
    cout << __builtin_popcount(mask);
    return 0;
}