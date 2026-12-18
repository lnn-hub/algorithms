#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;

vector<int> z_algo(const string& s) {
    int n = sz(s);
    vector<int> z(n);
    int l = 0, r = 0;

    for (int i = 1; i < n; i ++) {
        if (i <= r) z[i] = min(r-i+1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] - 1 > r) { l = i; r = i + z[i] - 1; }
    }
    return z;
}

int isPrefixOfWord(string sentence, string searchWord) {
    sentence += ' ';
    string temp = "";
    int cnt = 0;

    for (int i = 0; i < sz(sentence); i ++) {
        if (sentence[i] == ' ') {
            cnt++;

            if (sz(temp) >= sz(searchWord)) {
                string pre = searchWord + '#' + temp;
                vector<int> z = z_algo(pre);
                int tempSize = sz(searchWord);

                if (tempSize == z[tempSize+1]) return cnt;  
            } 
            temp = "";
        } else {
            temp += sentence[i];
        }
    }
    return -1;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin.tie(nullptr);

    string sentence = "i love eating burger", searchWord = "burg";
    cout << isPrefixOfWord(sentence, searchWord) << en;
    return 0;
}