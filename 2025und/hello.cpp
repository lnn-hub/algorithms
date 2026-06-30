#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;
typedef unsigned long long ull;

bool btd(string s) {
    int rem = 0;
    for (char c : s) {
        rem = (rem * 2 + (c - '0')) % 5;
    }
    return rem == 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    // if(btd(s)) cout << "Yes\n";
    // else cout << "No\n";

    while(cin >> s) {
        if(btd(s)) cout << "Yes\n";
        else cout << "No\n";
    }
    return 0;
}

