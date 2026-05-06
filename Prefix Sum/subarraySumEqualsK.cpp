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

class Solution {
public:
    int subarraysDivByK(vector<int>& nums, int k) {
        int n = nums.size();
        unordered_map<int,int> mp;
        mp[0] = 1;
        int cnt = 0;
        int sum = 0;

        for (int i = 0; i < n; i ++) {
            sum += nums[i];
            int uld = (sum % k + k) % k;

            if (mp.count(uld)) {
                cnt += mp[uld];
            }
            mp[uld]++;
        }
        return cnt;
    }
};
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    vector<int> nums = {1,1,1};
    int k = 2;

    Solution sol;
    cout << sol.subarraySum(nums, k) << en;

    return 0;
}
