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

string prepare(string s) {
    string res = "#";
    for (char c : s) {
        res += c;
        res += '#';
    }
    return res;
}
string get(string s) {
    string t = prepare(s);
    int n = sz(t);
    
    vector<int> p(n);
    int c = 0;
    int r = 0;

    for (int i = 0; i < n; i ++) {
        int mirror = 2 * c - i;
        if (i < r) p[i] = min(r - i, p[mirror]);
        while (i+1+p[i]<n && i-1-p[i]>=0 && t[i+1+p[i]]==t[i-1-p[i]]) p[i]++;
        if (i + p[i] > r) {
            c = i;
            r = i+p[i];
        }
    }
    int max_len = 0;
    int center = 0;

    for (int i = 0; i < n; i ++) {
        if (max_len < p[i]) {
            center = i;
            max_len = p[i];
        }
    }
    return s.substr((center-max_len)/2, max_len);
}