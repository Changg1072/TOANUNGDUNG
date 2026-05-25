#include <iostream>

using namespace std;

long long timUocNguyenToLonNhat(long long n) {
    long long maxPrime = -1;
    
    // Bước 1: Triệt tiêu toàn bộ các ước là 2
    while (n % 2 == 0) {
        maxPrime = 2;
        n /= 2; // hoặc n >>= 1 (dịch bit cho nhanh)
    }
    
    // Bước 2: Triệt tiêu các ước số lẻ từ 3 đến căn bậc hai của N
    // Lúc này n chắc chắn là số lẻ, nên ta chỉ cần duyệt i += 2
    for (long long i = 3; i * i <= n; i += 2) {
        while (n % i == 0) {
            maxPrime = i;
            n /= i;
        }
    }
    
    // Bước 3: Xử lý phần dư cuối cùng
    // Nếu sau khi chia hết mà n vẫn lớn hơn 2, thì bản thân phần còn lại 
    // chính là một số nguyên tố và cũng là ước nguyên tố lớn nhất.
    if (n > 2) {
        maxPrime = n;
    }
    
    return maxPrime;
}

int main() {
    long long n;
    cout << "Nhap N: ";
    cin >> n;
    
    cout << "Uoc so nguyen to lon nhat cua " << n << " la: " << timUocNguyenToLonNhat(n) << endl;
    return 0;
}