#include <iostream>
#include <cmath>
using namespace std;

// Khai báo mảng toàn cục để lưu kết quả của câu a
// Giả sử một số N = 20000 sẽ không có quá 100 thừa số nguyên tố khác nhau
int coSo[100];
int soMu[100];
int soLuong = 0; // Biến đếm xem có bao nhiêu thừa số nguyên tố

// Câu a: Hàm phân tích N và lưu vào mảng
void prime(int n) {
    if (n <= 1) return;

    if (n % 2 == 0) {
        int count = 0;
        while (n % 2 == 0) {
            count++;
            n /= 2;
        }
        // Lưu vào mảng
        coSo[soLuong] = 2;
        soMu[soLuong] = count;
        soLuong++;
    }

    for (int i = 3; i * i <= n; i += 2) {
        if (n % i == 0) {
            int count = 0;
            while (n % i == 0) {
                count++;
                n /= i;
            }
            // Lưu vào mảng
            coSo[soLuong] = i;
            soMu[soLuong] = count;
            soLuong++;
        }
    }

    if (n > 1) {
        coSo[soLuong] = n;
        soMu[soLuong] = 1;
        soLuong++;
    }
}

// Câu b: Áp dụng câu a) tính tổng các ước
long long sumOfDivisors() {
    long long sum = 1;
    // Duyệt qua các phần tử đã được lưu trong mảng ở câu a
    for (int i = 0; i < soLuong; i++) {
        long long p = coSo[i];
        long long a = soMu[i];
        
        // Công thức: (p^(a+1) - 1) / (p - 1)
        long long tuSo = pow(p, a + 1) - 1;
        long long mauSo = p - 1;
        sum *= (tuSo / mauSo);
    }
    return sum;
}

double tichCacUoc(int n) {
    int soLuongUoc = 1;
    // Tính số lượng các ước dựa trên mảng soMu[] đã lấy ở câu a
    for (int i = 0; i < soLuong; i++) {
        soLuongUoc *= (soMu[i] + 1);
    }
    
    // Công thức tính tích: N ^ (số lượng ước / 2)
    // Sử dụng hàm pow(cơ số, số mũ) trong thư viện <cmath>
    return pow(n, soLuongUoc / 2.0); 
}

// Hàm phụ trợ kiểm tra số nguyên tố cực nhanh
bool isPrime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

// Câu d: Hàm tìm số nguyên tố gần nhất
int nguyenToGanNhat(int n) {
    if (isPrime(n)) return n; // Nếu chính nó là số nguyên tố
    
    int distance = 1;
    while (true) {
        // Kiểm tra số nhỏ hơn trước (n - distance)
        if (n - distance > 1 && isPrime(n - distance)) {
            return n - distance;
        }
        // Sau đó kiểm tra số lớn hơn (n + distance)
        if (isPrime(n + distance)) {
            return n + distance;
        }
        distance++; // Tăng khoảng cách ra 2 phía nếu chưa tìm thấy
    }
}

int main() {
    int N;
    cout << "Nhap N = ";
    cin >> N;
    
    // Thực thi câu a
    prime(N);
    
    cout << "\n# Tra loi cau a:" << endl;
    cout << N << " = ";
    for (int i = 0; i < soLuong; i++) {
        cout << coSo[i] << "^" << soMu[i];
        if (i < soLuong - 1) cout << " * ";
    }
    cout << "\n";

    // Thực thi câu b
    long long tong = sumOfDivisors();
    cout << "\n# Tra loi cau b:" << endl;
    cout << "Tong cac uoc cua " << N << " la: " << tong << endl;

    return 0;
}