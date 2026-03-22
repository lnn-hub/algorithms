#include <bits/stdc++.h>                          // стандарт сангууд
using namespace std;                              // std:: ашиглахгүй болгоно

using ll = long long;                             // урт бүхэл тоо

struct SegTree3 {                                 // sum/min/max зэрэг хадгалах segment tree
    int n;                                        // массивын хэмжээ
    vector<ll> tsum;                              // сегментийн нийлбэр хадгална
    vector<ll> tmin;                              // сегментийн хамгийн бага утга
    vector<ll> tmax;                              // сегментийн хамгийн их утга

    void init(int n_) {                            // модны хэмжээ бэлтгэнэ
        n = n_;                                    // n-г хадгална
        tsum.assign(2 * n, 0);                     // sum-ийн мод (нейтрал 0)
        tmin.assign(2 * n, (ll)4e18);              // min-ийн мод (нейтрал +INF)
        tmax.assign(2 * n, (ll)-4e18);             // max-ийн мод (нейтрал -INF)
    }

    void build(const vector<ll>& a) {              // анхны массиваас мод барина
        for (int i = 0; i < n; i++) {              // бүх элемент дээр
            tsum[n + i] = a[i];                    // leaf дээр sum = a[i]
            tmin[n + i] = a[i];                    // leaf дээр min = a[i]
            tmax[n + i] = a[i];                    // leaf дээр max = a[i]
        }
        for (int i = n - 1; i >= 1; i--) {         // эцэг node-уудыг доороос дээш бодно
            int L = i << 1;                        // зүүн хүүхэд = 2*i
            int R = i << 1 | 1;                    // баруун хүүхэд = 2*i+1
            tsum[i] = tsum[L] + tsum[R];           // эцэг sum = 2 хүүхдийн sum нийлбэр
            tmin[i] = min(tmin[L], tmin[R]);       // эцэг min = 2 хүүхдийн min-ийн бага нь
            tmax[i] = max(tmax[L], tmax[R]);       // эцэг max = 2 хүүхдийн max-ийн их нь
        }
    }

    void update(int pos, ll val) {                  // point update: a[pos] = val
        int p = pos + n;                            // тухайн pos-ийн leaf индекс
        tsum[p] = val;                              // leaf дээр sum шинэчилнэ
        tmin[p] = val;                              // leaf дээр min шинэчилнэ
        tmax[p] = val;                              // leaf дээр max шинэчилнэ
        for (p >>= 1; p; p >>= 1) {                 // эцэг рүүгээ дээш явна (p/=2)
            int L = p << 1;                         // зүүн хүүхэд
            int R = p << 1 | 1;                     // баруун хүүхэд
            tsum[p] = tsum[L] + tsum[R];            // sum-г дахин бодно
            tmin[p] = min(tmin[L], tmin[R]);        // min-г дахин бодно
            tmax[p] = max(tmax[L], tmax[R]);        // max-г дахин бодно
        }
    }

    void query(int l, int r, ll &sum, ll &mn, ll &mx) { // range query: [l..r]-ийн sum/min/max
        sum = 0;                                      // sum эхлэлт (нейтрал)
        mn  = (ll)4e18;                               // min эхлэлт (+INF)
        mx  = (ll)-4e18;                              // max эхлэлт (-INF)

        l += n;                                       // l-г leaf түвшин рүү шилжүүлнэ
        r += n;                                       // r-г leaf түвшин рүү шилжүүлнэ
        while (l <= r) {                              // 2 үзүүр огтлолцох хүртэл
            if (l & 1) {                              // l баруун хүүхэд бол -> энэ сегментийг авна
                sum += tsum[l];                       // sum дээр нэмнэ
                mn = min(mn, tmin[l]);                // min-г шинэчилнэ
                mx = max(mx, tmax[l]);                // max-г шинэчилнэ
                l++;                                  // l-г дараагийнх руу шилжүүлнэ
            }
            if (!(r & 1)) {                           // r зүүн хүүхэд бол -> энэ сегментийг авна
                sum += tsum[r];                       // sum дээр нэмнэ
                mn = min(mn, tmin[r]);                // min-г шинэчилнэ
                mx = max(mx, tmax[r]);                // max-г шинэчилнэ
                r--;                                  // r-г өмнөх рүү шилжүүлнэ
            }
            l >>= 1;                                  // l-г эцэг рүү (l/=2)
            r >>= 1;                                  // r-г эцэг рүү (r/=2)
        }
    }
};

int main() {
    ios::sync_with_stdio(false);                      // хурдан IO
    cin.tie(nullptr);                                 // хурдан IO

    int n, q;                                         // n=хэмжээ, q=асуулт
    cin >> n >> q;                                    // уншина
    vector<ll> a(n);                                  // массив зарлана
    for (int i = 0; i < n; i++) cin >> a[i];          // массив уншина

    SegTree3 st;                                      // мод үүсгэнэ
    st.init(n);                                       // санах ой бэлтгэнэ
    st.build(a);                                      // build хийнэ

    while (q--) {                                     // бүх query-г ажиллуулна
        int type;                                     // query-ийн төрөл
        cin >> type;                                  // уншина
        if (type == 1) {                              // update
            int idx; ll val;                          // idx, шинэ утга
            cin >> idx >> val;                        // уншина
            --idx;                                    // 1-index -> 0-index
            st.update(idx, val);                      // update хийнэ
        } else {                                      // range query
            int l, r;                                 // [l..r]
            cin >> l >> r;                            // уншина
            --l; --r;                                 // 1-index -> 0-index
            ll sum, mn, mx;                           // хариунууд
            st.query(l, r, sum, mn, mx);              // query хийнэ
            cout << sum << " " << mn << " " << mx << "\n"; // хэвлэнэ
        }
    }
    return 0;                                         // дуусна
}