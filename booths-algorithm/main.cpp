#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

int minimum_expression(string s) {
    int n = s.size();
    int i = 0, j = 1, k = 0;
    
    // Стрингийг 2 дахин залгахын оронд %n ашиглаж болно 
    // эсвэл s += s хийж болно. %n нь санах ойд хэмнэлттэй.
    while (i < n && j < n && k < n) {
        char a = s[(i + k) % n];
        char b = s[(j + k) % n];
        
        if (a == b) {
            k++;
        } else {
            if (a > b) i = i + k + 1;
            else j = j + k + 1;
            
            if (i == j) j++; // Заагчууд давхцаж болохгүй
            k = 0; // Харьцуулах уртыг тэглэнэ
        }
    }
    return min(i, j); // Хамгийн бага стринг эхлэх индекс
}

int main() {
    string s;
    cin >> s;
    
    int start_index = minimum_expression(s);
    int n = s.size();
    
    // Үр дүнг хэвлэх (эхлэх цэгээс n урттай)
    for (int i = 0; i < n; i++) {
        cout << s[(start_index + i) % n];
    }
    cout << endl;
    
    return 0;
}