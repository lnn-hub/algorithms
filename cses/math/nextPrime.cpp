#include<iostream>
using namespace std;
#define LL unsigned long long int

const LL mod = 1e9 + 7;

struct vect{
	LL a;
	LL b;
};

LL bc(LL a, LL b){ // a > b
	LL s1 = 1, s2 = 1;
	b = max(b, a - b);
	for(LL i = b + 1; i <= a; i++) s1 = (s1*i);
	for(LL i = 2; i <= a - b; i++) s2 = (s2*i);
	return s1 / s2;
}
int main() {
	int a;
	cin >> a;
	vect d[a];

	for(int i = 0; i < a; i++) cin >> d[i].a >> d[i].b;
	for(int i = 0; i < a; i++) cout << bc(d[i].a, d[i].b) << endl;
	return 0;
}