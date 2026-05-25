#include <iostream>
#include <cmath>

using namespace std;

long long sumOfDivisors(long long n) {
    long long sum = 0;
    for (int i = 1; i <= sqrt(n); i++) {
        if (n % i == 0) {
            // Nếu i là ước, thì n/i cũng là ước
            if (i * i == n) {
                sum += i; // Trường hợp số chính phương, chỉ cộng 1 lần
            } else {
                sum += i + (n / i);
            }
        }
    }
    return sum;
}

int main() {
    long long n;
    cout << "Nhap n: ";
    cin >> n;
    cout << "Tong cac uoc cua " << n << " la: " << sumOfDivisors(n) << endl;
    return 0;
}