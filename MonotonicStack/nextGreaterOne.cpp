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
#define boost ios::sync_with_stdio(false); cin.tie(nullptr)

const int MID = 1e5 + 7;

vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2){
    vector<int> ans;
    
    for (int i = 0; i < nums1.size(); i ++) {
        int idx = find(all(nums2), nums1[i]) - nums2.begin();

        stack<int> st;
        for (int j = idx+1; j < nums2.size(); j ++) {
            while (!st.empty() && st.top() < nums2[j]) {
                st.pop();
            }
            st.push(nums2[j]);
            if (st.top() > nums2[idx]) break;
        }
        if (!st.empty() && st.top() > nums2[idx]) ans.pb(st.top());
        else ans.pb(-1);
    }

    return ans;
}

signed main() {
    boost;

    vector<int> nums1 = {4,1,2};
    vector<int> nums2 = {1,3,4,2};
    vector<int> ans = nextGreaterElement(nums1, nums2);

    for (int i = 0; i < ans.size(); i ++) {
        cout << ans[i] << " ";
    } 

    cout << '\n';
    return 0;
}