#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>

using namespace std;

struct Point {
    int id; // Lưu ID để biết là điểm thứ mấy
    vector<double> coords; // Tọa độ gốc
    vector<double> norm_coords; // Tọa độ đã chuẩn hóa
};

// 1. Hàm tính khoảng cách Euclidean
double euclideanDistance(const Point& A, const Point& B) {
    double sum = 0.0;
    for (size_t i = 0; i < A.norm_coords.size(); ++i) {
        sum += (A.norm_coords[i] - B.norm_coords[i]) * (A.norm_coords[i] - B.norm_coords[i]);
    }
    return sqrt(sum);
}

// 2. Hàm tính Cosine Similarity (dùng cho mảng gốc để in kết quả)
double cosineSimilarity(const vector<double>& A, const vector<double>& B) {
    double dotProduct = 0.0, normA = 0.0, normB = 0.0;
    for (size_t i = 0; i < A.size(); ++i) {
        dotProduct += A[i] * B[i];
        normA += A[i] * A[i];
        normB += B[i] * B[i];
    }
    if (normA == 0.0 || normB == 0.0) return 0.0;
    return dotProduct / (sqrt(normA) * sqrt(normB));
}

// Hàm so sánh để sắp xếp theo chiều thứ 1 (chiều 0 trong mảng)
bool compareX(const Point& p1, const Point& p2) {
    return p1.norm_coords[0] < p2.norm_coords[0];
}

// 3. Thuật toán Vét cạn (Dùng khi số điểm chia quá nhỏ, <= 3)
pair<Point, Point> bruteForceClosest(vector<Point>& pts, int left, int right, double& minDist) {
    minDist = 1e9;
    pair<Point, Point> bestPair;
    for (int i = left; i <= right; ++i) {
        for (int j = i + 1; j <= right; ++j) {
            double d = euclideanDistance(pts[i], pts[j]);
            if (d < minDist) {
                minDist = d;
                bestPair = {pts[i], pts[j]};
            }
        }
    }
    return bestPair;
}

// 4. THUẬT TOÁN CHIA ĐỂ TRỊ (DIVIDE AND CONQUER)
pair<Point, Point> closestPairRecursive(vector<Point>& pts, int left, int right, double& minDist) {
    // Điều kiện dừng: Nếu có từ 3 điểm trở xuống, dùng vét cạn
    if (right - left <= 3) {
        return bruteForceClosest(pts, left, right, minDist);
    }

    int mid = left + (right - left) / 2;
    Point midPoint = pts[mid];

    // Trị (Conquer): Gọi đệ quy 2 nửa
    double dl, dr;
    pair<Point, Point> pairLeft = closestPairRecursive(pts, left, mid, dl);
    pair<Point, Point> pairRight = closestPairRecursive(pts, mid + 1, right, dr);

    minDist = min(dl, dr);
    pair<Point, Point> bestPair = (dl < dr) ? pairLeft : pairRight;

    // Gộp (Combine): Tìm các điểm lân cận đường ranh giới
    vector<Point> strip;
    for (int i = left; i <= right; ++i) {
        if (abs(pts[i].norm_coords[0] - midPoint.norm_coords[0]) < minDist) {
            strip.push_back(pts[i]);
        }
    }

    // Kiểm tra trong vùng ranh giới
    for (size_t i = 0; i < strip.size(); ++i) {
        for (size_t j = i + 1; j < strip.size(); ++j) {
            double d = euclideanDistance(strip[i], strip[j]);
            if (d < minDist) {
                minDist = d;
                bestPair = {strip[i], strip[j]};
            }
        }
    }
    return bestPair;
}

int main() {
    vector<Point> points;
    ifstream file("B.csv");
    
    // Đọc dữ liệu từ file B.csv
    string line, val;
    int idCount = 1;
    while (getline(file, line)) {
        stringstream ss(line);
        Point p;
        p.id = idCount++;
        double magnitude_sq = 0;
        
        while (getline(ss, val, ',')) {
            if (!val.empty()) {
                double v = stod(val);
                p.coords.push_back(v);
                magnitude_sq += v * v;
            }
        }
        
        // Chuẩn hóa vector
        double magnitude = sqrt(magnitude_sq);
        for(double v : p.coords) {
            p.norm_coords.push_back(v / magnitude);
        }
        points.push_back(p);
    }

    // Sắp xếp các điểm theo chiều thứ nhất để chuẩn bị cho Divide and Conquer
    sort(points.begin(), points.end(), compareX);

    // Chạy thuật toán
    double minDist;
    pair<Point, Point> bestMatch = closestPairRecursive(points, 0, points.size() - 1, minDist);

    // Tính lại Cosine để hiển thị kết quả cuối cùng
    double maxCosine = cosineSimilarity(bestMatch.first.coords, bestMatch.second.coords);

    cout << "Do tuong dong Cosine lon nhat: " << fixed << setprecision(6) << maxCosine << "\n";
    cout << "Dat duoc giua 2 diem:\n";
    cout << "- Diem ID: " << bestMatch.first.id << "\n";
    cout << "- Diem ID: " << bestMatch.second.id << "\n";

    return 0;
}