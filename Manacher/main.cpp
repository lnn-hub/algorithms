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

// 1. beltgeh
string prepare(string s) {
    string res = "#";
    for (char c : s) {
        res += c;
        res += '#';
    }
    return res;
}
string manacher(string s) {
    string t = prepare(s);
    int n = t.size();
    vector<int> p(n, 0);  // p[i]-n i tseg deer tovtei palindromin radios
    int c = 0;    // Odoogin hamgiin baruun tiish sunasan palindrom tov
    int r = 0;    // Terhuu palindroming baruun hyzgaar

    for (int i = 0; i < n; i ++) {
        // 2. Tolin tusgalin logic
        // i_mirror ni i-iin c tovtei haritsuulsn zuun talin tolin tusgal
        int mirror = 2 * c - i;

        // herev i ni r-in dotor baival omnoh medeellig ashiglana
        if (i < r) {
            p[i] = min(r-i, p[mirror]);
        }

        // 3. Tovoos telj shalgah
        // p[i]-in utgaas tsaash temdegtuud ijil baiga esehig shalgana
        while (i + 1 + p[i] < n && i - 1 - p[i] >= 0 && 
            t[i+1+p[i]] == t[i-1-p[i]]) {
            p[i]++;
        }

        // 4. Tov bolon baruun hyzgarig shinechleh
        // Herev shineer oldson pal omnoh r-ees davj garval c ba r -ig shinechlene
        if (i + p[i] > r) {
            c = i;
            r = i + p[i];
        }
    }

    // 5. Hamgiin urt palig butsaah
    int max_len = 0;
    int center_index = 0;
    for (int i = 0; i < n; i ++) {
        if (p[i] > max_len) {
            max_len = p[i];
            center_index = i;
        }
    }

    // Eh textees hargalzah hesgiig avah
    // (center_index - max_len) / 2 нь эх текст дэх эхлэх индекс юм
    return s.substr((center_index - max_len) / 2, max_len);
}
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    string s; cin >> s;
    cout << manacher(s) << en;
    return 0;
}