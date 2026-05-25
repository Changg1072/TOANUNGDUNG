#include <iostream>
#include <cmath>
#include <vector>

using namespace std;

bool isPrime(long long n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (long long i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

long long findNearestPrime(long long n) {
    if (isPrime(n)) {
        return n;
    }

    long long lower = n - 1;
    long long upper = n + 1;
    long long m;
    while (true) {

        bool lowerIsPrime = (lower > 1) && isPrime(lower);
        bool upperIsPrime = isPrime(upper);

        if (lowerIsPrime && upperIsPrime) {
            return upper;
        } else if (lowerIsPrime) {
            return lower;
        } else if (upperIsPrime) {
            return upper;
        }
        if (lower > 1) lower--;
        upper++;
    }
}
long long gcd(long long a, long long b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

void printPerfectNumbers(long long n) {
    cout << "--- YEU CAU 3 ---" << endl;
    long long sum =0;
    cout << "Cac so hoan hao nho hon " << n << " la:\n";
    for (int p = 2; p <= 31; p++) {
        if (isPrime(p)) {
            long long mersenne = (1LL << p) - 1; 
            
            if (isPrime(mersenne)) {
                long long perfectNumber = (1LL << (p - 1)) * mersenne; 
                
                if (perfectNumber <= n) {
                    cout << perfectNumber << " ";
                    sum+= perfectNumber;
                } else {
                    break; 
                }
            }
        }
    }
    cout << "Tong cua chung la: " << sum;
    cout << endl;
}

void timNguyenToCungNhau(long long n) {
    vector<long long> danhSach;
    long long tong = 0;
    for (long long i = 1; i <= n; i++) {
        if (gcd(i, n) == 1) {
            danhSach.push_back(i);
            tong += i;
        }
    }

    cout << "--- YEU CAU 1 ---" << endl;
    cout << "So luong cac so nguyen to cung nhau voi " << n << " la: " << danhSach.size() << " so." << endl;
    cout << "Danh sach cac so do (Liet ke):" << endl;
    for (long long i = 0; i < danhSach.size(); i++) {
        cout << danhSach[i] << " ";
    }
    cout << "Tong cua chung la: " << tong << endl;
    cout << endl;
}


long long ChiaHetCho3(long long n) {
    long long phanDu = n % 3;
    if (phanDu == 1 || phanDu == -2) return n - 1; 
    if (phanDu == 2 || phanDu == -1) return n + 1; 
    return n; 
}
int main() {
    long long n;
    cout << "Nhap vao mot so nguyen: ";
    cin >> n;
    timNguyenToCungNhau(n);
    long long m = findNearestPrime(n);
    cout << "--- YEU CAU 2 ---" << endl;
    cout << m << " la so nguyen to gan nhat voi "<< n << endl;
    printPerfectNumbers(m);
    cout << "--- YEU CAU 4 ---" << endl;
    long long s = ChiaHetCho3(n);
    cout << "So gan " << n << " nhat va chia het cho 3 la: "<< s;
    return 0;
}