#include <iostream>
#include <cmath>

using namespace std;

// Hàm kiểm tra số nguyên tố
bool isPrime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    
    // Tối ưu hóa bằng cách kiểm tra đến căn bậc hai của n
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

void findNearestPrime(int n) {
    // Nếu bản thân n đã là số nguyên tố
    if (isPrime(n)) {
        cout << "Ban than so " << n << " da la so nguyen to." << endl;
        return;
    }

    int lower = n - 1;
    int upper = n + 1;

    while (true) {
        // Kiểm tra số nhỏ hơn gần nhất (phải > 1)
        bool lowerIsPrime = (lower > 1) && isPrime(lower);
        // Kiểm tra số lớn hơn gần nhất
        bool upperIsPrime = isPrime(upper);

        if (lowerIsPrime && upperIsPrime) {
            cout << "Co hai so nguyen to gan nhat la: " << lower << " va " << upper << endl;
            break;
        } else if (lowerIsPrime) {
            cout << "So nguyen to gan nhat la: " << lower << endl;
            break;
        } else if (upperIsPrime) {
            cout << "So nguyen to gan nhat la: " << upper << endl;
            break;
        }

        if (lower > 1) lower--;
        upper++;
    }
}

int main() {
    int n;
    cout << "Nhap vao mot so nguyen: ";
    cin >> n;

    findNearestPrime(n);

    return 0;
}