#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define en '\n'

typedef long long ll;
typedef unsigned long long ull;

class Solution {
public:
    const static int m1 = 1e9 + 7, m2 = 1e9 + 9;
    const static int P1 = 131, P2 = 137;

    struct Hash {
        int n;
        vector<ull> h1,h2,p1,p2;

        void build(const vector<int> &s) {
            n = sz(s);
            p1.assign(n+1, 1);
            p2.assign(n+1, 1);
            h1.assign(n+1, 0);
            h2.assign(n+1, 0);

            for (int i = 0; i < n; i ++) {
                p1[i+1] = (p1[i] * P1) % m1;
                p2[i+1] = (p2[i] * P2) % m2;

                h1[i+1] = (h1[i] * P1 + (s[i]+1)) % m1;
                h2[i+1] = (h2[i] * P2 + (s[i]+1)) % m2;
            }
        }
        ull get_hash(int i, int j) {
            ull a = (h1[j+1] - (h1[i] * p1[j-i+1]) % m1 + m1) % m1;
            ull b = (h2[j+1] - (h2[i] * p2[j-i+1]) % m2 + m2) % m2;
            return (a << 32) | b; 
        }
    };
    int findLength(vector<int>& nums1, vector<int>& nums2) {
        Hash hash1, hash2;
        hash1.build(nums1);
        hash2.build(nums2);
        int n = sz(nums1);
        int m = sz(nums2);

        int l = 1, r = min(n, m);
        vector<ull> hashes;
        hashes.reserve(n);
        int ans = 0;
        
        while (l <= r) {
            int mid = l + (r - l) / 2;
            bool con = false;
            hashes.clear();

            for (int i = 0; i + mid <= n; i ++) hashes.pb(hash1.get_hash(i, i+mid-1));
            sort(all(hashes));

            for (int i = 0; i + mid <= m; i ++) {
                ull temp = hash2.get_hash(i, i+mid-1);
                if (binary_search(all(hashes), temp)) con = true;
            }

            if (con) {
                ans = mid;
                l = mid+1;
            } else r = mid-1;
        }
        return ans;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    Solution sol;

    vector<int> n1_1 = {1, 2, 3, 2, 1};
    vector<int> n2_1 = {3, 2, 1, 4, 7};
    cout << "Example 1 Output: " << sol.findLength(n1_1, n2_1) << en; // Хүлээгдэж буй хариу: 3

    vector<int> n1_2 = {0, 0, 0, 0, 0};
    vector<int> n2_2 = {0, 0, 0, 0, 0};
    cout << "Example 2 Output: " << sol.findLength(n1_2, n2_2) << en; // Хүлээгдэж буй хариу: 5

    return 0;
}