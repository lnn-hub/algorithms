#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define pb push_back
#define en '\n'

// Чиний бичсэн хурдан Iterative Segment Tree
struct Tree {
    int n; 
    vector<int> t;

    void init(int n_) {
        n = 1;
        while (n < n_) n <<= 1;
        t.assign(2 * n, 0);
    }

    void update(int pos, int u) {
        int p = pos + n;
        t[p] += u;
        for (p >>= 1; p; p >>= 1) {
            t[p] = t[p << 1] + t[p << 1 | 1];
        }
    }

    int query(int l, int r) {
        if (l > r) return 0;
        int res = 0;
        l += n; r += n;
        while (l <= r) {
            if (l & 1) res += t[l++];
            if (!(r & 1)) res += t[r--];
            l >>= 1; r >>= 1;
        }
        return res;
    }
};

struct Query {
    int l, r, id;
};

int main() {
    // Оролт гаралтыг хурдасгах
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    if (!(cin >> n >> q)) return 0;

    vector<int> a(n);
    vector<int> coords; 
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        coords.pb(a[i]); // Бүх утгыг цуглуулна
    }

    // --- COORDINATE COMPRESSION ---
    // 1. Утгуудыг эрэмбэлэх
    sort(all(coords));
    // 2. Давхардлыг арилгах
    coords.erase(unique(all(coords)), coords.end());
    // 3. Анхны утгуудыг шахсан (0-ээс эхэлсэн) индексээр солих
    for (int i = 0; i < n; i++) {
        a[i] = lower_bound(all(coords), a[i]) - coords.begin();
    }

    vector<Query> qss(q);
    for (int i = 0; i < q; i++) {
        cin >> qss[i].l >> qss[i].r;
        qss[i].l--; qss[i].r--; // 0-based индекс рүү шилжүүлэх
        qss[i].id = i;
    }

    // Хүсэлтүүдийг баруун хилээр нь эрэмбэлэх
    sort(all(qss), [](const Query &x, const Query &y) {
        return x.r < y.r;
    });

    Tree st;
    st.init(n);

    // map-ны оронд массив ашиглаж байгаа тул хандалт O(1) болж хурдасна
    vector<int> last_pos(coords.size(), -1);
    vector<int> ans(q);
    int curr_r = 0;

    for (int i = 0; i < q; i++) {
        // Өмнөх curr_r-ээс одоогийн асуултын r хүртэл үргэлжлүүлэн алхана
        while (curr_r <= qss[i].r) {
            int val = a[curr_r];
            // Хэрэв энэ утга өмнө нь гарсан бол хуучин байрлалыг унтраана
            if (last_pos[val] != -1) {
                st.update(last_pos[val], -1);
            }
            // Шинэ байрлалыг асааж, бүртгэнэ
            st.update(curr_r, 1);
            last_pos[val] = curr_r;
            curr_r++;
        }
        // Segment Tree-гээс хариугаа авах
        ans[qss[i].id] = st.query(qss[i].l, qss[i].r);
    }

    for (int i = 0; i < q; i++) {
        cout << ans[i] << en;
    }

    return 0;
}