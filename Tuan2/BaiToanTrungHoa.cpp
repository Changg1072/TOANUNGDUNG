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
    int n;
    cout << "Nhap so luong phuong trinh (k): ";
    cin >> n;

    vector<long long> rem(n), num(n);
    long long prod = 1;

    for (int i = 0; i < n; i++) {
        cout << "Nhap a[" << i << "] va m[" << i << "]: ";
        cin >> rem[i] >> num[i];
        prod *= num[i];
    }

    long long result = 0;
    for (int i = 0; i < n; i++) {
        long long pp = prod / num[i];
        result += rem[i] * getInverse(pp, num[i]) * pp;
    }

    result %= prod;

    cout << "Nghiem nho nhat x la: " << result << endl;
    cout << "Cac nghiem tong quat co dang: " << result << " + k * " << prod << endl;

    return 0;
}