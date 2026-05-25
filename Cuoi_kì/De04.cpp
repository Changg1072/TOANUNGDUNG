#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Hàm tìm ước số nguyên tố lớn nhất của N (Ý a)
long long timUocNguyenToLonNhat(long long n) {
    long long maxPrime = -1;

    // Xử lý trường hợp chia hết cho 2
    while (n % 2 == 0) {
        maxPrime = 2;
        n /= 2;
    }

    // Xử lý các số lẻ từ 3 trở đi
    for (long long i = 3; i <= sqrt(n); i += 2) {
        while (n % i == 0) {
            maxPrime = i;
            n /= i; // Tiếp tục chia để loại bỏ hoàn toàn ước số i
        }
    }

    // Nếu n sau cùng vẫn lớn hơn 2, thì n chính là ước nguyên tố lớn nhất
    if (n > 2) {
        maxPrime = n;
    }

    return maxPrime;
}

// Hàm kiểm tra số hoàn hảo (tổng các ước thực sự bằng chính nó)
bool kiemTraHoanHao(long long n) {
    if (n < 2) return false;
    long long sum = 1; 

    // Chỉ cần duyệt đến căn bậc 2 của n
    for (long long i = 2; i <= sqrt(n); ++i) {
        if (n % i == 0) {
            sum += i;
            if (i != n / i) {
                sum += n / i;
            }
        }
    }
    return sum == n;
}

int main() {
    // --- Câu a ---
    long long N = 95777;
    long long M = timUocNguyenToLonNhat(N);
    
    cout << "a) Voi N = " << N << ", uoc so nguyen to lon nhat la M = " << M << "\n\n";

    // --- Câu b ---
    vector<long long> danhSachHoanHao;
    long long tongHoanHao = 0;

    // Tìm các số hoàn hảo nhỏ hơn M
    for (long long i = 2; i < M; ++i) {
        if (kiemTraHoanHao(i)) {
            danhSachHoanHao.push_back(i);
            tongHoanHao += i;
        }
    }

    // In kết quả số lượng, danh sách và tổng
    cout << "b) So luong cac so hoan hao nho hon " << M << " la: " << danhSachHoanHao.size() << "\n";
    
    cout << "Danh sach cac so hoan hao: ";
    if (danhSachHoanHao.empty()) {
        cout << "Khong co so hoan hao nao";
    } else {
        for (size_t i = 0; i < danhSachHoanHao.size(); ++i) {
            cout << danhSachHoanHao[i] << (i == danhSachHoanHao.size() - 1 ? "" : ", ");
        }
    }
    cout << "\n";
    
    cout << "Tong cua chung la: " << tongHoanHao << "\n";

    return 0;
}