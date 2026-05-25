#include <iostream>
#include <vector>

using namespace std;

// Hàm tìm Ước chung lớn nhất (Greatest Common Divisor)
int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

// Hàm thực hiện Yêu cầu 1
void timNguyenToCungNhau(int n) {
    vector<int> danhSach;
    long long tong = 0;

    // Tìm các số nguyên tố cùng nhau với N
    for (int i = 1; i <= n; i++) {
        if (gcd(i, n) == 1) {
            danhSach.push_back(i);
            tong += i;
        }
    }

    cout << "--- YEU CAU 1 ---" << endl;
    cout << "So luong cac so nguyen to cung nhau voi " << n << " la: " << danhSach.size() << " so." << endl;
    cout << "Tong cua chung la: " << tong << endl;
    
    cout << "Danh sach cac so do (Liet ke):" << endl;
    for (int i = 0; i < danhSach.size(); i++) {
        cout << danhSach[i] << " ";
        // Xống dòng cho dễ nhìn cứ mỗi 20 số
        if ((i + 1) % 20 == 0) cout << endl; 
    }
    cout << endl;
}

// Hàm thực hiện Yêu cầu 2
void soNguyenToDacBiet(int n) {
    cout << "\n--- YEU CAU 2 ---" << endl;
    cout << "Yeu cau: Tim so nguyen to gan N (" << n << ") nhat va chia het cho 3." << endl;
    // Giải thích logic Toán học
    cout << "Giai thich: Theo dinh nghia, so nguyen to duy nhat chia het cho 3 chinh la so 3." << endl;
    cout << "=> Ket qua: 3" << endl;
}

int main() {
    int N = 403;
    
    cout << "KET QUA CHUONG TRINH CHO N = " << N << "\n" << endl;
    
    // Gọi các hàm thực thi
    timNguyenToCungNhau(N);
    soNguyenToDacBiet(N);

    return 0;
}

/*
int UCLN (int a,int b){
    if(b==0) return a;
    return UCLN(b,a%b);
}
void cau_a_chan(int n){
    long long sum = 0;
    int count = 0;
    cout << "Cac so nguyen to cung nhau voi " << n << " la: ";
    for(int i =1;i<= n;i++){
        if(UCLN(i,n) == 1){
            cout << i << " ";
            sum += i;
            count++;
        }
    }
    cout << "\nSo luong so nguyen to cung nhau voi " << n << " la: " << count << endl;
    cout << "Tong cac so nguyen to cung nhau voi " << n << " la: " << sum << endl;
}
*/