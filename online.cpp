#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n; cin >> n;
    int count = 0;
    
    for (int i = 1; i * i <= n; i ++) {
        if (n % i == 0) {
            count++;

            if (i * i != n) {
                count++;
            }
        }
    }
    cout << count << '\n';
}

int main() {
    int n; cin >> n;
    
    while (n --) solve(); 
    return 0;
}