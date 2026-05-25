#include <iostream>
#include <cmath>

using namespace std;

// Hàm kiểm tra số nguyên tố
bool isPrime(long long num) {
    if (num < 2) return false;
    for (long long i = 2; i <= sqrt(num); ++i) {
        if (num % i == 0) return false;
    }
    return true;
}

// Hàm tính số Fibonacci thứ n
long long fibonacci(int n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    long long a = 0, b = 1, c;
    for (int i = 2; i <= n; ++i) {
        c = a + b;
        a = b;
        b = c;
    }
    return b;
}

int main() {
    int n;
    cout << "Nhap n: ";
    cin >> n;

    long long fn = fibonacci(n);
    cout << "f(" << n << ") = " << fn << "\n";

    long long lower = fn, upper = fn;
    
    // Tìm số nguyên tố nhỏ hơn hoặc bằng fn
    while (lower >= 2 && !isPrime(lower)) {
        lower--;
    }
    
    // Tìm số nguyên tố lớn hơn hoặc bằng fn
    while (!isPrime(upper)) {
        upper++;
    }

    // So sánh khoảng cách để tìm số gần nhất
    long long closest = upper; 
    if (lower >= 2) {
        // Ưu tiên số nhỏ hơn nếu khoảng cách bằng nhau
        if ((fn - lower) <= (upper - fn)) {
            closest = lower; 
        }
    }

    cout << "So nguyen to gan f(" << n << ") nhat la: " << closest << "\n";

    return 0;
}