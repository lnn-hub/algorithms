#include <bits/stdc++.h>
using namespace std;

#define sz(x) ((int)(x).size())
#define en '\n'

typedef long long ll;
typedef unsigned long long ull;

const int maxn = 1e6 + 7;
const int m1 = 1e9 + 7;
const int m2 = 1e9 + 9;
const int P1 = 131, P2 = 137; // Суурь тоог илүү том болгох нь найдвартай

ll h1[maxn], h2[maxn], rh1[maxn], rh2[maxn], p1[maxn], p2[maxn];

// Хаш утгыг нэгтгэж 64-бит болгох (Collision багасгах)
inline ull get_combined(ll a, ll b) {
    return (ull(a) << 32) | ull(b);
}

void build(const string& s, int n) {
    p1[0] = 1; p2[0] = 1;
    h1[0] = 0; h2[0] = 0;
    rh1[0] = 0; rh2[0] = 0;

    for (int i = 0; i < n; i++) {
        p1[i+1] = (p1[i] * P1) % m1;
        p2[i+1] = (p2[i] * P2) % m2;

        h1[i+1] = (h1[i] * P1 + (s[i] - 'a' + 1)) % m1;
        h2[i+1] = (h2[i] * P2 + (s[i] - 'a' + 1)) % m2;
        
        // Reverse hash-ийг эхнээс нь тооцох нь ойлгомжтой
        rh1[i+1] = (rh1[i] * P1 + (s[n-1-i] - 'a' + 1)) % m1;
        rh2[i+1] = (rh2[i] * P2 + (s[n-1-i] - 'a' + 1)) % m2;
    }
}

inline ull get_fwd(int i, int j) {
    ll f1 = (h1[j+1] - (h1[i] * p1[j-i+1]) % m1 + m1) % m1;
    ll f2 = (h2[j+1] - (h2[i] * p2[j-i+1]) % m2 + m2) % m2;
    return get_combined(f1, f2);
}

inline ull get_bwd(int i, int j, int n) {
    int l = n - 1 - j;
    int r = n - 1 - i;
    ll b1 = (rh1[r+1] - (rh1[l] * p1[r-l+1]) % m1 + m1) % m1;
    ll b2 = (rh2[r+1] - (rh2[l] * p2[r-l+1]) % m2 + m2) % m2;
    return get_combined(b1, b2);
}

int main() {
    // Хурд нэмэх стандарт тохиргоо
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    if (!(cin >> s)) return 0;

    int n = sz(s);
    build(s, n);

    int max_len = 0, start_idx = 0;

    // 1. Сондгой урттай палиндром (Төв нь тэмдэгт дээр)
    for (int i = 0; i < n; i++) {
        int low = 0, high = min(i, n - 1 - i);
        int current_r = 0;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (get_fwd(i - mid, i + mid) == get_bwd(i - mid, i + mid, n)) {
                current_r = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        int cur_len = 2 * current_r + 1;
        if (cur_len > max_len) {
            max_len = cur_len;
            start_idx = i - current_r;
        }
    }

    // 2. Тэгш урттай палиндром (Төв нь хоёр тэмдэгтийн дунд)
    for (int i = 0; i < n - 1; i++) {
        if (s[i] != s[i+1]) continue; // Эхний хоёр тэмдэгт ижил биш бол алгасах (Pruning)
        
        int low = 1, high = min(i + 1, n - 1 - i);
        int current_r = 0;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (get_fwd(i - mid + 1, i + mid) == get_bwd(i - mid + 1, i + mid, n)) {
                current_r = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        int cur_len = 2 * current_r;
        if (cur_len > max_len) {
            max_len = cur_len;
            start_idx = i - current_r + 1;
        }
    }

    // substr ашиглахгүйгээр шууд хэвлэх нь хурдан
    cout << s.substr(start_idx, max_len) << en;

    return 0;
}