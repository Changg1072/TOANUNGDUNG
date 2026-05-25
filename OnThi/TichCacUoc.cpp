#include <iostream>
#include <cmath>

using namespace std;

// Hàm đếm số lượng ước của n
int countDivisors(long long n) {
    int count = 0;
    for (int i = 1; i <= sqrt(n); i++) {
        if (n % i == 0) {
            if (i * i == n) {
                count += 1; // Số chính phương
            } else {
                count += 2; // Cặp ước (i, n/i)
            }
        }
    }
    return count;
}

int main() {
    long long n;
    cout << "Nhap n: ";
    cin >> n;

    int d = countDivisors(n);
    
    // Tính n^(d/2)
    // Lưu ý: Tích các ước tăng rất nhanh, dễ vượt quá giới hạn long long
    double product = pow(n, d / 2.0);

    cout << "So luong uoc: " << d << endl;
    cout << "Tich cac uoc: " << (long long)product << endl;

    return 0;
}