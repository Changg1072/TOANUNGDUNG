#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Hàm tính trực tiếp xác suất hôm nay ăn món target, biết hôm qua ăn món given
double calculateProbability(const vector<string>& data, string given_yesterday, string target_today) {
    int total_given = 0;
    int count_target_after_given = 0;

    for (size_t i = 0; i < data.size() - 1; ++i) {
        if (data[i] == given_yesterday) {
            total_given++; // Đếm số lần ăn món given (có ngày tiếp theo)
            if (data[i+1] == target_today) {
                count_target_after_given++; // Đếm số lần chuyển sang món target
            }
        }
    }

    if (total_given == 0) return 0.0;
    return (double)count_target_after_given / total_given;
}

int main() {
    vector<string> data = {
        "Banh my", "Pho", "Bun", "Pizza", "Banh my", 
        "Pho", "Bun", "Pizza", "Pizza", "Banh my", 
        "Banh my", "Pho", "Pho", "Pho", "Bun", "Pho"
    };

    double prob = calculateProbability(data, "Pho", "Banh my");
    cout << "Xac suat: " << prob << endl;

    return 0;
}