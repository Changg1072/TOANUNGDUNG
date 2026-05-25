// Fermat's theorem and Euler's theorem
//(x + y)mod m = (x mod m + y mod m) mod m 
//(x - y)mod m = (x mod m - y mod m) mod m
//(x * y)mod m = ((x mod m) * (y mod m)) mod m
//(x^n)mod m = ((x mod m)^n) mod m
#include <iostream>
using namespace std;

long long gcd(long long a, long long b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

long long eulerPhi(long long n) {
    long long result = n;
    for (long long i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            while (n % i == 0)
                n /= i;
            result -= result / i;
        }
    }
    if (n > 1)
        result -= result / n;
    return result;
}

bool isPrime(long long n) {
    if (n < 2) return false;
    for (long long i = 2; i * i <= n; i++) {
        if (n % i == 0) return false;
    }
    return true;
}

long long bipow(long long x, long long n, long long m) {
    long long res = 1;
    x %= m;
    while (n > 0) {
        if (n % 2 == 1) res = (res * x) % m;
        x = (x * x) % m;
        n /= 2;
    }
    return res;
}

int main() {
    long long x, m;
    cout << "Nhap x m: ";
    cin >> x >> m;

    if (gcd(x, m) != 1) {
        cout << "gcd(" << x << ", " << m << ") != 1 -> Khong thoa man dieu kien." << endl;
    } else {
        long long phi = eulerPhi(m);
        cout << "Euler Phi(" << m << ") = " << phi << endl;
        cout << "(" << x << "^" << phi << ") % " << m << " = " << bipow(x, phi, m) << endl;

        if (isPrime(m)) {
            cout << "Fermat (" << m << " la SNT):" << endl;
            cout << "(" << x << "^" << m - 1 << ") % " << m << " = " << bipow(x, m - 1, m) << endl;

            long long k;
            cout << "Nhap k (test giam so mu): ";
            cin >> k;
            
            cout << "(" << x << "^" << k << ") % " << m << " = " << bipow(x, k, m) << endl;
            cout << "(" << x << "^(" << k << " % " << m - 1 << ")) % " << m << " = " << bipow(x, k % (m - 1), m) << endl;
        } else {
            cout << "m khong phai so nguyen to -> Bo qua Fermat." << endl;
        }
    }

    return 0;
}