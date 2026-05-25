#include <iostream>

using namespace std;

// Hàm tính f(n) % m
long long fibonacciMod(long long n, long long m) {
    if (n == 0) return 0;
    if (n == 1) return 1 % m;
    
    long long a = 0, b = 1 % m, c;
    for (long long i = 2; i <= n; ++i) {
        // Áp dụng mod m ở mỗi bước cộng để tránh tràn số
        c = (a + b) % m;
        a = b;
        b = c;
    }
    return b;
}

// Hàm tính lũy thừa modulo: (base^exp) % mod
long long powerMod(long long base, long long exp, long long mod) {
    long long res = 1;
    base = base % mod;
    
    while (exp > 0) {
        if (exp % 2 == 1) {
            res = (res * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    return res;
}

int main() {
    long long n, m;
    cout << "Nhap n va m: ";
    cin >> n >> m;

    // Bước 1: Tính f(n) % m
    long long fn_mod_m = fibonacciMod(n, m);

    // Bước 2: Tính (f(n) % m)^n % m
    long long result = powerMod(fn_mod_m, n, m);

    cout << "Gia tri cua f(" << n << ")^" << n << " mod " << m << " la: " << result << "\n";

    return 0;
}