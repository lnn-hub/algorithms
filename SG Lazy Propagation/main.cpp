#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;

struct Lazy {
    int n, h; 
    vector<ll> t, lazy;

    void init(int n_) {
        n = 1;
        h = 0;
        while (n < n_) {
            n <<= 1;
            h++;
        }
        t.assign(2*n, 0);
        lazy.assign(n, 0); // navchnuudad lazy hamaagu tul n hemjeetei biahad bolno
    }
    void build(const vector<int>& a) {
        for (int i = 0; i < sz(a); i ++) t[n+i] = a[i];
        for (int i = n-1; i > 0; i --) t[i] = t[i<<1] + t[i<<1|1];
    }

    // Тухайн зангилааны утгыг шинэчлэх туслах функц
    void apply(int p, ll value, int k) {
        t[p] += value * k;
        if (p < n) lazy[p] += value;
    }

    // push deeres doosh ni lazy utguudig tulheh
    void push(int p) {
        for (int s = h; s > 0; s--) {
            int i = p >> s;
            if (lazy[i] != 0) {
                apply(i << 1, lazy[i], 1 << (s - 1));
                apply(i << 1 | 1, lazy[i], 1 << (s - 1));
                lazy[i] = 0;
            }
        }
    }

    // dooros deesh ni modni utgig shinechleh 
    void build_up(int p) {
        int k = 2; // huuhduudin hariutsaj baiga mujiin urt
        while (p > 1) {
            p >>= 1;
            t[p] = t[p << 1] + t[p << 1 | 1] + lazy[p] * k;
            k <<= 1;
        }
    }

    // [l, r] mujid val utgiig nemeh
    void update(int l, int r, ll val) {
        l += n; r += n;
        int left = l, right = r;

        // 1. Дээрээс ирж буй хуучин lazy утгуудыг цэвэрлэх
        push(left);
        push(right);

        // 2. Утгуудыг шинэчлэх
        int k = 1;
        while (l <= r) {
            if (l & 1) apply(l++, val, k);
            if (!(r & 1)) apply(r--, val, k);
            l >>= 1; r >>= 1; k <<= 1;
        }

        // 3. Өөрчлөгдсөн зангилаануудын дээшээх нийлбэрүүдийг шинэчлэх
        build_up(left);
        build_up(right);
    }

    ll query(int l, int r) {
        ll res = 0;
        l += n; r += n;

        // Нийлбэр олохоос өмнө бүх lazy-г түлхэж цэвэрлэнэ
        push(l);
        push(r);

        while (l <= r) {
            if (l & 1) res += t[l++];
            if (!(r & 1)) res += t[r--];
            l >>= 1; r >>= 1; 
        }
        return res;
    }
};

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    vector<int> a = {1, 2, 3, 4, 5}; 
    Lazy st;
    st.init(sz(a));
    st.build(a);

    cout << "Анхны нийлбэр (0, 4): " << st.query(0, 4) << "\n"; // 15
    
    // [1, 3] мужийн тоонууд дээр 10-ыг нэмнэ. {1, 12, 13, 14, 5} болно.
    st.update(1, 3, 10);
    
    cout << "Шинэчлэгдсэний дараах нийлбэр (0, 4): " << st.query(0, 4) << '\n'; // 45
    cout << "Индекс 1-ийн утга: " << st.query(1, 1) << '\n'; // 12

    return 0;
}