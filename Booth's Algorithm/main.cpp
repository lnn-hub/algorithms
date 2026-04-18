#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pb push_back
#define ff first
#define ss second
#define _ << " " <<
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define all(x) (x).begin(), (x).end()

const int N = 1e9 + 7;
const ll INF = (ll)4e18;

// Booth's Algorithm
string minimal_rotation(const string &s) {
    int n = s.size();
    string t = s + s; // бүх rotation substring-ээр оршдог
    int i = 0, j = 1, k = 0; // candidate indices

    while (i < n && j < n) {
        k = 0; // rotation[i] ба rotation[j]-ийг тэмдэгт бүрээр харьцуулж эхлэх offset

        // rotation[i] vs rotation[j] тэмдэгт бүрээр харьцуулалт
        while (k < n && t[i + k] == t[j + k]) 
            k++; // адил тэмдэгт байгаа бол дараагийн тэмдэгт рүү шилжих

        if (k == n) break; 
        // Хэрвээ бүх тэмдэгт адилхан бол хоёр rotation яг ижил → minimal rotation аль нь байгааг мэдэж болно

        if (t[i + k] > t[j + k]) {
            // rotation[i] том → minimal болох боломжгүй
            i = i + k + 1; // i-г дараагийн candidate руу шилжүүлж хасна
            if (i == j) i++; // i, j давхцсан бол i-г нэгээр нэмнэ
        } else {
            // rotation[j] том → minimal болох боломжгүй
            j = j + k + 1; // j-г дараагийн candidate руу шилжүүлж хасна
            if (i == j) j++; // i, j давхцсан бол j-г нэгээр нэмнэ
        }
    }

    int start = min(i, j);
    return t.substr(start, n);
}

signed main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr);

    string s;
    cin >> s;

    cout << minimal_rotation(s) << '\n';
    return 0;
}