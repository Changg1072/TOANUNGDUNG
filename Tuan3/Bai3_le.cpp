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
    // --- BAI 1 ---
    vector<long long> rem1 = {2, 4, 6, 9, 11};
    vector<long long> num1 = {3, 5, 7, 11, 13};
    
    int n1 = rem1.size();
    long long prod1 = 1;

    for (int i = 0; i < n1; i++) {
        prod1 *= num1[i];
    }

    long long result1 = 0;
    for (int i = 0; i < n1; i++) {
        long long pp = prod1 / num1[i];
        result1 += rem1[i] * getInverse(pp, num1[i]) * pp;
    }
    result1 %= prod1;

    cout << "--- De Le ---" << endl;
    cout << "Giai he phuong trinh:" << endl;
    for(int i = 0; i < n1; i++){
        cout << "x = " << rem1[i] << " mod " << num1[i] << endl;
    }
    cout << "------------------------" << endl;
    cout << "Nghiem nho nhat x la: " << result1 << endl;
    cout << "Cac nghiem tong quat co dang: " << result1 << " + k * " << prod1 << endl;
    cout << endl << endl;
}