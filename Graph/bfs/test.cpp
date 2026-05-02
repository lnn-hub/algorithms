class Solution {
public:
    vector<int> z_algo(string s) {
        int n = s.size();
        vector<int> z(n);
        int l = 0, r = 0;

        for (int i = 1; i < n; i ++) {
            if (i <= r) z[i] = min(r-i+1, z[i-l]);
            while (i + z[i] < n && s[z[i]] == s[i+z[i]]) z[i]++;
            if (i + z[i] -1 > r) { l = i; r = i+z[i]-1; }
        }
        z[0] = n;
        return z;
    }
    string longestPrefix(string s) {
        string rev = s;
        int n = s.size();
        int max_len = 0;

        vector<int> z = z_algo(s);
        for (int i = 1; i < n; i ++) {
            if (i + z[i] == n) max_len = max(max_len, z[i]);
        }
        return s.substr(0, max_len);
    }
};