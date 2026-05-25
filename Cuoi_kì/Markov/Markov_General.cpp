#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

// Hàm in ma trận ra màn hình căn lề đẹp mắt
void printMatrix(const vector<vector<double>>& matrix, const string& title) {
    cout << "--- " << title << " ---\n";
    for (const auto& row : matrix) {
        for (double val : row) {
            cout << setw(8) << fixed << setprecision(4) << val << " ";
        }
        cout << "\n";
    }
    cout << "--------------------------------------------------\n";
}

// Hàm tính xác suất hệ thống chuyển từ trạng thái xuất phát đến trạng thái đích sau n bước
double calculateProbability(const vector<vector<double>>& P, int start_state, int target_state, int num_steps) {
    int n = P.size();
    
    // Khởi tạo vector trạng thái ban đầu (v0)
    vector<double> current_v(n, 0.0);
    current_v[start_state - 1] = 1.0; 

    // Nhân vector trạng thái với ma trận P qua từng bước thời gian
    for (int step = 0; step < num_steps; step++) {
        vector<double> next_v(n, 0.0);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                next_v[j] += current_v[i] * P[i][j];
            }
        }
        current_v = next_v;
    }

    // Trả về xác suất tại trạng thái đích mong muốn
    return current_v[target_state - 1];
}

// Hàm hỗ trợ in kết quả cho một loạt các bước
void solveScenario(const vector<vector<double>>& P, int start, int target, const vector<int>& steps) {
    cout << "Gia su he thong bat dau o trang thai " << start << ":\n";
    for (int step : steps) {
        double prob = calculateProbability(P, start, target, step);
        cout << "- Xac suat lam viec o trang thai " << target 
             << " sau " << step << " buoc la: " 
             << fixed << setprecision(4) << prob << "\n";
    }
    cout << "--------------------------------------------------\n";
}

int main() {
    // Ma trận xác suất chuyển trạng thái P từ đề bài
    vector<vector<double>> P = {
        {0.0, 0.5,  0.3,  0.2},
        {0.1, 0.2,  0.55, 0.15},
        {0.4, 0.3,  0.2,  0.1},
        {0.0, 0.25, 0.35, 0.4}
    };

    // IN MA TRẬN MARKOV BAN ĐẦU
    printMatrix(P, "MA TRAN CHUYEN TRANG THAI (P)");

    // Yêu cầu 1: Bắt đầu ở 3, tính xác suất đến 1 sau 1, 2, 3 bước
    solveScenario(P, 3, 1, {1, 2, 3});

    // Yêu cầu 2: Bắt đầu ở 2, tính xác suất đến 4 sau 2, 4 bước
    solveScenario(P, 2, 4, {2, 4});

    return 0;
}