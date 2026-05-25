#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

// 1. Hàm tính giá trị f(x)
double f(double x) {
    double tu_so = log10(2 * x * x + 1) + exp(8 * x) + 14 * x * x - 6 * x;
    double mau_so = 2 * x * x + 1;
    return (tu_so / mau_so) - 4 * x * x;
}

// 2. Hàm tính đạo hàm xấp xỉ f'(x)
double gradient(double x) {
    double h = 1e-6; 
    return (f(x + h) - f(x - h)) / (2.0 * h);
}

// 3. Thuật toán Gradient Descent với Momentum
void MomentumGradientDescent(double x0, double learningRate, double momentum, int N, double epsilon) {
    double x = x0;
    double velocity = 0.0;
    
    for (int i = 1; i <= N; i++) {
        double grad = gradient(x);
        
        // Điều kiện dừng
        if (abs(grad) < epsilon) {
            cout << "=> Thuat toan hoi tu tai buoc lap thu: " << i << "\n";
            break;
        }
        
        // Cập nhật Momentum
        velocity = momentum * velocity - learningRate * grad;
        x += velocity;
    }
    
    // In kết quả
    cout << fixed << setprecision(6);
    cout << "Gia tri x toi uu        : x = " << x << "\n";
    cout << "Gia tri be nhat cua f(x): f(x) = " << f(x) << "\n";
}

int main() {
    // Cập nhật tham số từ đề bài
    double x0 = -2.0;           
    double learningRate = 0.001; 
    double momentum = 0.01;      
    int N = 1000;                
    double epsilon = 1e-5;       
    
    cout << "--- KET QUA THUC THI MOMENTUM GRADIENT DESCENT ---\n";
    cout << "Tham so: x0 = " << x0 << ", gamma = " << learningRate << ", alpha = " << momentum << "\n\n";
    
    MomentumGradientDescent(x0, learningRate, momentum, N, epsilon);
    
    return 0;
}