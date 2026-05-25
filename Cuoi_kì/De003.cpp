#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Hàm kiểm tra số nguyên tố
bool kiemTraNguyenTo(int n) {
    if (n < 2) return false;
    for (int i = 2; i <= sqrt(n); ++i) {
        if (n % i == 0) return false;
    }
    return true;
}

int main() {
    int M = 50;
    int N = 500;
    vector<int> danhSachNT;
    int tongNT = 0;

    // Tìm và lưu các số nguyên tố
    for (int i = M; i <= N; ++i) {
        if (kiemTraNguyenTo(i)) {
            danhSachNT.push_back(i);
            tongNT += i;
        }
    }

    // In kết quả ý a
    cout << "So luong cac so nguyen to: " << danhSachNT.size() << "\n";
    
    cout << "Danh sach cac so nguyen to: ";
    for (size_t i = 0; i < danhSachNT.size(); ++i) {
        cout << danhSachNT[i] << (i == danhSachNT.size() - 1 ? "" : ", ");
    }
    cout << "\n";
    
    cout << "Tong cua chung: " << tongNT << "\n\n";
    
    int mucTieu = 300;
    int khoangCachNhoNhat = N; // Khởi tạo với một số đủ lớn

    // Tìm khoảng cách nhỏ nhất từ các số nguyên tố đến 300
    for (int p : danhSachNT) {
        int khoangCach = abs(p - mucTieu);
        if (khoangCach < khoangCachNhoNhat) {
            khoangCachNhoNhat = khoangCach;
        }
    }

    // In ra tất cả các số nguyên tố có cùng khoảng cách nhỏ nhất đó
    cout << "So nguyen to gan voi " << mucTieu << " nhat la: ";
    for (int p : danhSachNT) {
        if (abs(p - mucTieu) == khoangCachNhoNhat) {
            cout << p << " ";
        }
    }
    cout << "(Cach " << khoangCachNhoNhat << " don vi)\n";

    return 0;
}