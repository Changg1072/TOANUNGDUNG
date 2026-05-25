#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Hàm kiểm tra số hoàn hảo (tổng các ước thực sự bằng chính nó)
bool isPerfect(int n) {
    if (n < 2) return false;
    int sum = 1; // Luôn có ước là 1
    
    // Chỉ cần duyệt đến căn bậc 2 của n để tối ưu thời gian
    for (int i = 2; i <= sqrt(n); ++i) {
        if (n % i == 0) {
            sum += i;
            // Cộng thêm phần ước đối xứng nếu nó khác i
            if (i != n / i) {
                sum += n / i;
            }
        }
    }
    return sum == n;
}

// Hàm kiểm tra số nguyên tố
bool isPrime(int n) {
    if (n < 2) return false;
    for (int i = 2; i <= sqrt(n); ++i) {
        if (n % i == 0) return false;
    }
    return true;
}

int main() {
    // --- Câu a ---
    int N = 9000;
    vector<int> perfectNumbers;

    // Tìm các số hoàn hảo nhỏ hơn N
    for (int i = 2; i < N; ++i) {
        if (isPerfect(i)) {
            perfectNumbers.push_back(i);
        }
    }

    cout << "a) So luong cac so hoan hao nho hon " << N << " la: " << perfectNumbers.size() << "\n";
    cout << "Danh sach cac so hoan hao: ";
    for (size_t i = 0; i < perfectNumbers.size(); ++i) {
        cout << perfectNumbers[i] << (i == perfectNumbers.size() - 1 ? "" : ", ");
    }
    cout << "\n\n";

    // --- Câu b ---
    if (!perfectNumbers.empty()) {
        // Lấy số hoàn hảo lớn nhất (phần tử cuối cùng trong mảng)
        int M = perfectNumbers.back(); 
        cout << "b) Cho M = " << M << " (So hoan hao lon nhat vua tim duoc)\n";

        int lower = M;
        int upper = M;

        // Dò lùi để tìm số nguyên tố nhỏ hơn gần nhất
        while (lower >= 2 && !isPrime(lower)) {
            lower--;
        }
        
        // Dò tiến để tìm số nguyên tố lớn hơn gần nhất
        while (!isPrime(upper)) {
            upper++;
        }

        // So sánh khoảng cách để chọn ra số gần nhất
        int closestPrime = upper;
        int minDistance = upper - M;

        if (lower >= 2 && (M - lower) <= (upper - M)) {
            closestPrime = lower;
            minDistance = M - lower;
        }

        cout << "So nguyen to gan " << M << " nhat la: ";
        
        // Bắt trường hợp nếu có 2 số nguyên tố cách đều M ở 2 phía
        if (lower >= 2 && (M - lower) == (upper - M)) {
            cout << lower << " va " << upper;
        } else {
            cout << closestPrime;
        }
        cout << " (Cach " << minDistance << " don vi)\n";
    } else {
        cout << "b) Khong tim thay so hoan hao nao nho hon " << N << "\n";
    }

    return 0;
}