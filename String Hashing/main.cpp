#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;

const int maxn = 1e6 + 5;
const ll M1 = 1e9 + 7;
const ll M2 = 1e9 + 9;
const ll P1 = 31, P2 = 37;

ll h1[maxn], h2[maxn], p1[maxn], p2[maxn];

void build(string s) {
    int n = s.size();
    p1[0] = p2[0] = 1;
    h1[0] = h2[0] = 0;
    
    for (int i = 0; i < n; i++) {
        p1[i+1] = (p1[i] * P1) % M1;
        p2[i+1] = (p2[i] * P2) % M2;
        // Horner-ийн аргаар hash-аа байгуулах
        h1[i+1] = (h1[i] * P1 + (s[i] - 'a' + 1)) % M1;
        h2[i+1] = (h2[i] * P2 + (s[i] - 'a' + 1)) % M2;
    }
}

// i-ээс j хүртэлх substring-ийн hash-ийг pair байдлаар буцаах
pair<ll, ll> get_hash(int i, int j) {
    ll res1 = (h1[j+1] - h1[i] * p1[j-i+1] % M1 + M1) % M1;
    ll res2 = (h2[j+1] - h2[i] * p2[j-i+1] % M2 + M2) % M2;
    return {res1, res2};
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

// 1. Тэмдэгт мөрийг өгөх
    string s = "abacaba";
    cout << "String: " << s << endl;
    cout << "Indices: 0123456" << endl << endl;

    // 2. Hash массивуудыг байгуулах
    build(s);

    // 3. Хоёр хэсгийг харьцуулж үзье
    // Хэсэг 1: s[0..2] -> "aba"
    // Хэсэг 2: s[4..6] -> "aba"
    // Хэсэг 3: s[1..3] -> "bac"

    pair<ll, ll> hash1 = get_hash(0, 2);
    pair<ll, ll> hash2 = get_hash(4, 6);
    pair<ll, ll> hash3 = get_hash(1, 3);

    cout << "s[0..2] (aba) Hash: {" << hash1.first << ", " << hash1.second << "}" << endl;
    cout << "s[4..6] (aba) Hash: {" << hash2.first << ", " << hash2.second << "}" << endl;
    cout << "s[1..3] (bac) Hash: {" << hash3.first << ", " << hash3.second << "}" << endl << endl;

    // Шалгалт 1: s[0..2] ба s[4..6]
    if (hash1 == hash2) {
        cout << "UR DUN 1: s[0..2] bolon s[4..6] IJILKHEN baina!" << endl;
    } else {
        cout << "UR DUN 1: Edgeer heseguud oor baina." << endl;
    }

    // Шалгалт 2: s[0..2] ба s[1..3]
    if (hash1 == hash3) {
        cout << "UR DUN 2: s[0..2] bolon s[1..3] IJILKHEN baina!" << endl;
    } else {
        cout << "UR DUN 2: s[0..2] bolon s[1..3] OOR baina." << endl;
    }
    return 0;
}