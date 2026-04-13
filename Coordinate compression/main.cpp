#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    vector<int> a = {10, 1000000, 50, 1000000, 500};

    // 1. huulj avna 
    vector<int> b = a;

    // 2. unique bolon binary_search ashiglahin omn zaaval erembelne
    sort(all(b));

    // 3. davhardsan utguudig bur moson ustgan
    b.erase(unique(all(b)), b.end());

    // 4. aliva x utgiin shahagdsan shin index iig olj ogoh lambda func bichij ogno
    // lower_bound ashiglan x-iin bairlalig O(log N) hugtsaand hurdan olno.
    auto get = [&](ll x) {
        // ehlelin tsegees tuhain bairlal hurtelh zaig tootsolno
        // 0 -ees ehelsen indexiig butsaana.
        return lower_bound(all(b), x) - b.begin();
    };

    // 5. 'm' ni niit ylgatai (unique) elementiiin too
    int m = size(b);
    cout << m << en;
    return 0;
}