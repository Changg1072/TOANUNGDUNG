/*
câu 3: Giải hệ phương trình đồng dư sau
đề 1: x = 2 mod 3 
x = 4 mod 5
x = 6 mod 7
x = 9 mode 11
x = 11 mod 13
b, 1 3
2 5
3 7
4 11
5 17
*/
#include <iostream>
#include <vector>

using namespace std;

long long getInverse(long long n, long long mod) {
    long long m0 = mod, t, q;
    long long x0 = 0, x1 = 1;
    if (mod == 1) return 0;
    while (n > 1) {
        q = n / mod;
        t = mod;
        mod = n % mod, n = t;
        t = x0;
        x0 = x1 - q * x0;
        x1 = t;
    }
    if (x1 < 0) x1 += m0;
    return x1;
}
int main() {
    vector<long long> rem2 = {1, 2, 3, 4, 5};
    vector<long long> num2 = {3, 5, 7, 11, 17};
    
    int n2 = rem2.size();
    long long prod2 = 1;

    for (int i = 0; i < n2; i++) {
        prod2 *= num2[i];
    }

    long long result2 = 0;
    for (int i = 0; i < n2; i++) {
        long long pp = prod2 / num2[i];
        result2 += rem2[i] * getInverse(pp, num2[i]) * pp;
    }
    result2 %= prod2;

    cout << "--- De Chan ---" << endl;
    cout << "Giai he phuong trinh:" << endl;
    for(int i = 0; i < n2; i++){
        cout << "x = " << rem2[i] << " mod " << num2[i] << endl;
    }
    cout << "------------------------" << endl;
    cout << "Nghiem nho nhat x la: " << result2 << endl;
    cout << "Cac nghiem tong quat co dang: " << result2 << " + k * " << prod2 << endl;

    return 0;
}