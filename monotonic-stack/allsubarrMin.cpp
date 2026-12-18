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

const int mod = 1e9 + 7;

int sumSubarrayMins(vector<int>& arr) {
    int n = arr.size();
    vector<int> left(n), right(n);
    stack<int> st;

    for (int i = 0; i < n; i ++) {
        while (!st.empty() && arr[st.top()] > arr[i]) {
            st.pop();
        }

        if (st.empty()) {
            // өмнө нь жижиг элемент байхгүй → бүгдийг хамарна
            left[i] = i + 1;
        } else {
            // хамгийн ойрын жижиг element хүртэл зай
            left[i] = i - st.top();
        }

        st.push(i);
    }

    while (!st.empty()) st.pop();

    for (int i = n-1; i >= 0; i --) {
        while (!st.empty() && arr[st.top()] >= arr[i]) {
            st.pop();
        }

        if (st.empty()) {
            right[i] = n - i;
        } else {
            right[i] = st.top() - i;
        }

        st.push(i);
    }

    long long result = 0;
    
    for (int i = 0; i < n; i ++) {
        long long temp = (long long)arr[i] * left[i] * right[i];
        result = (result + temp) % mod;
    }

    return result;
}

signed main() {
    boost;

    vector<int> arr1 = {3,1,2,4};
    vector<int> arr2 = {11,81,94,43,3};

    cout << sumSubarrayMins(arr1) << ' ';
    cout << sumSubarrayMins(arr2) << ' ';
    return 0;
}
