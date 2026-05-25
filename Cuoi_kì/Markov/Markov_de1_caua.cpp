#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <iomanip>
#include <algorithm>

using namespace std;

// Hàm xây dựng ma trận trạng thái P
void buildTransitionMatrix(const vector<string>& data, 
                           map<string, map<string, double>>& P, 
                           vector<string>& states) {
    
    map<string, int> total_count;
    map<string, map<string, int>> transition_count;

    // Lọc danh sách các món ăn (trạng thái) không trùng lặp
    for (const string& food : data) {
        if (find(states.begin(), states.end(), food) == states.end()) {
            states.push_back(food);
        }
    }

    // Đếm số lần chuyển trạng thái từ ngày i sang ngày i+1
    for (size_t i = 0; i < data.size() - 1; ++i) {
        string today = data[i];
        string tomorrow = data[i+1];
        
        transition_count[today][tomorrow]++;
        total_count[today]++;
    }

    // Tính xác suất chuyển trạng thái để lập ma trận P
    for (const string& today : states) {
        for (const string& tomorrow : states) {
            if (total_count[today] > 0) {
                P[today][tomorrow] = (double)transition_count[today][tomorrow] / total_count[today];
            } else {
                P[today][tomorrow] = 0.0;
            }
        }
    }
}

int main() {
    // Dữ liệu lịch sử ăn sáng
    vector<string> data = {
        "Banh my", "Pho", "Bun", "Pizza", "Banh my", 
        "Pho", "Bun", "Pizza", "Pizza", "Banh my", 
        "Banh my", "Pho", "Pho", "Pho", "Bun", "Pho"
    };

    map<string, map<string, double>> P;
    vector<string> states;

    buildTransitionMatrix(data, P, states);

    // In Ma trận trạng thái P (Câu a)
    cout << "--- KET QUA MA TRAN TRANG THAI P ---\n";
    cout << setw(10) << "";
    for (const string& s : states) cout << setw(12) << s;
    cout << "\n";

    for (const string& row : states) {
        cout << setw(10) << row;
        for (const string& col : states) {
            cout << setw(12) << fixed << setprecision(2) << P[row][col];
        }
        cout << "\n";
    }

    // In kết quả Câu b
    cout << "\n--- KET QUA CAU B ---\n";
    cout << "Xac suat an 'Banh my' biet hom qua an 'Pho': " << P["Pho"]["Banh my"] << "\n";

    return 0;
}