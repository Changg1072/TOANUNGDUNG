#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

// 1. Khai báo hàm số f(y, z)
double f(double y, double z) {
    if (z >= 0) {
        return z - z * y + log10(1.0 + exp(-z));
    } else {
        // Giả sử -xy trong đề là lỗi đánh máy của -zy vì hàm chỉ có 2 biến y, z
        return -z * y + log10(exp(z) + 1.0);
    }
}

// 2. Tính đạo hàm riêng theo y (Xấp xỉ số học)
double gradY(double y, double z) {
    double h = 1e-6;
    return (f(y + h, z) - f(y - h, z)) / (2.0 * h);
}

// 3. Tính đạo hàm riêng theo z (Xấp xỉ số học)
double gradZ(double y, double z) {
    double h = 1e-6;
    return (f(y, z + h) - f(y, z - h)) / (2.0 * h);
}

// 4. Hàm Gradient Descent with Momentum cho 2 biến
void MomentumGradientDescent2D(double y0, double z0, double lamda, double beta, int iterations) {
    double y = y0;
    double z = z0;
    double vy = 0.0; // Vận tốc ban đầu theo trục y
    double vz = 0.0; // Vận tốc ban đầu theo trục z

    for (int i = 1; i <= iterations; i++) {
        // Tính gradient tại điểm hiện tại
        double gy = gradY(y, z);
        double gz = gradZ(y, z);

        // Cập nhật vận tốc (Momentum)
        vy = beta * vy - lamda * gy;
        vz = beta * vz - lamda * gz;

        // Cập nhật vị trí
        y += vy;
        z += vz;

        // Bắt lỗi tràn số nếu hàm phân kỳ
        if (isnan(y) || isinf(y) || isnan(z) || isinf(z)) {
            cout << "=> Ham so phan ky tai buoc lap " << i << ".\n";
            break;
        }
    }

    // In kết quả
    cout << fixed << setprecision(6);
    cout << "Gia tri toi uu dat duoc sau " << iterations << " buoc lap:\n";
    cout << "y = " << y << "\n";
    cout << "z = " << z << "\n";
    cout << "Gia tri (nho nhat) cua f(y, z) = " << f(y, z) << "\n";
}

int main() {
    // Các tham số khởi tạo từ đề bài
    double z0 = 10.0;
    double y0 = 1.0;
    double v0 = 0.0; // Vận tốc ban đầu = 0
    double lamda = 0.0001;
    double beta = 0.4;
    
    // Đề không cho số bước lặp, ta chạy 10,000 bước để xem xu hướng hội tụ
    int iterations = 10000; 

    cout << "--- KET QUA CHAY CHUONG TRINH ---\n";
    MomentumGradientDescent2D(y0, z0, lamda, beta, iterations);

    return 0;
}