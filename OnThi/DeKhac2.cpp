#include <iostream>
#include <vector>

using namespace std;

// 1. Hàm kiểm tra số nguyên tố
bool isPrime(long long n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (long long i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

// 2. Hàm tìm ước số nguyên tố lớn nhất của N
long long timUocNguyenToLonNhat(long long n) {
    long long maxPrime = -1;
    
    // Chia liên tục cho 2
    while (n % 2 == 0) {
        maxPrime = 2;
        n >>= 1; 
    }
    
    // Chia cho các số lẻ từ 3 trở đi
    for (long long i = 3; i * i <= n; i += 2) {
        while (n % i == 0) {
            maxPrime = i;
            n = n / i;
        }
    }
    
    // Nếu phần còn lại lớn hơn 2, nó chính là ước nguyên tố lớn nhất
    if (n > 2) {
        maxPrime = n;
    }
    
    return maxPrime;
}

// 3. Hàm xử lý yêu cầu về số hoàn hảo nhỏ hơn M
void xuLySoHoanHao(long long M) {
    vector<long long> danhSach;
    long long tong = 0;
    
    // Tái sử dụng công thức Euclid - Euler đã học
    for (int p = 2; p <= 31; p++) {
        if (isPrime(p)) {
            long long mersenne = (1LL << p) - 1;
            if (isPrime(mersenne)) {
                long long perfectNumber = (1LL << (p - 1)) * mersenne;
                if (perfectNumber < M) { // Chỉ lấy số nhỏ hơn M
                    danhSach.push_back(perfectNumber);
                    tong += perfectNumber;
                } else {
                    break;
                }
            }
        }
    }
    
    cout << "--- CAU 1.1: SO HOAN HAO NHO HON M ---" << endl;
    cout << "So luong: " << danhSach.size() << " so" << endl;
    cout << "Liet ke: ";
    for (long long x : danhSach) cout << x << " ";
    cout << "\nTong cua chung la: " << tong << endl << endl;
}

// 4. Hàm xử lý yêu cầu về số nguyên tố bé hơn M
void xuLySoNguyenTo(long long M) {
    vector<long long> danhSach;
    long long tong = 0;
    
    for (long long i = 2; i < M; i++) {
        if (isPrime(i)) {
            danhSach.push_back(i);
            tong += i;
        }
    }
    
    cout << "--- CAU 1.2: SO NGUYEN TO BE HON M ---" << endl;
    cout << "Liet ke (hien thi 15 so moi dong cho de nhin):" << endl;
    for (int i = 0; i < danhSach.size(); i++) {
        cout << danhSach[i] << "\t";
        if ((i + 1) % 15 == 0) cout << endl;
    }
    cout << "\n\nTong cac so nguyen to do la: " << tong << endl;
}

int main() {
    long long N = 11530;
    
    cout << "N = " << N << endl;
    
    // Tìm M
    long long M = timUocNguyenToLonNhat(N);
    cout << "=> M (Uoc so nguyen to lon nhat cua N) = " << M << "\n\n";
    
    // Gọi các hàm xử lý
    xuLySoHoanHao(M);
    xuLySoNguyenTo(M);

    return 0;
}