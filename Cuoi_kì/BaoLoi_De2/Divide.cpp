#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iomanip>

using namespace std;

// Bổ sung toán tử == để thuận tiện kiểm tra điểm nằm trong/ngoài
struct Point { 
    double x, y; 
    
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

bool comparePoints(Point p1, Point p2) {
    return p1.x < p2.x || (p1.x == p2.x && p1.y < p2.y);
}

double crossProduct(Point O, Point A, Point B) {
    return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
}

// Bổ sung: Hàm tính khoảng cách thực tế (để tìm cạnh nhỏ nhất)
double realDist(Point p1, Point p2) {
    return sqrt((p1.x - p2.x)*(p1.x - p2.x) + (p1.y - p2.y)*(p1.y - p2.y));
}

// Hàm hỗ trợ để merge
vector<Point> mergeHulls(vector<Point> leftHull, vector<Point> rightHull) {
    vector<Point> combined = leftHull;
    combined.insert(combined.end(), rightHull.begin(), rightHull.end());
    
    int n = combined.size(), k = 0;
    if (n == 0) return {};
    
    vector<Point> hull(2 * n);
    sort(combined.begin(), combined.end(), comparePoints);

    for (int i = 0; i < n; ++i) {
        while (k >= 2 && crossProduct(hull[k - 2], hull[k - 1], combined[i]) <= 0) k--;
        hull[k++] = combined[i];
    }
    for (int i = n - 2, t = k + 1; i >= 0; i--) {
        while (k >= t && crossProduct(hull[k - 2], hull[k - 1], combined[i]) <= 0) k--;
        hull[k++] = combined[i];
    }
    hull.resize(k - 1);
    return hull;
}

// 4. Thuật toán Divide and Conquer
vector<Point> divideAndConquerHull(vector<Point> pts) {
    if (pts.size() <= 5) return mergeHulls(pts, {}); // Điều kiện dừng đệ quy
    
    int mid = pts.size() / 2;
    vector<Point> leftHull = divideAndConquerHull(vector<Point>(pts.begin(), pts.begin() + mid));
    vector<Point> rightHull = divideAndConquerHull(vector<Point>(pts.begin() + mid, pts.end()));
    
    return mergeHulls(leftHull, rightHull);
}

int main() {
    // Lưu lại danh sách gốc để lát nữa in Câu C đúng thứ tự đề bài
    vector<Point> original_points = {
        {6, 2}, {8, 3}, {4, 10}, {3, 5}, {16, 5}, 
        {9, 7}, {11, 6}, {10, 12}, {8, 9}, {7, 6}
    };
    
    // Copy ra một mảng để chạy thuật toán (vì thuật toán yêu cầu mảng bị sort)
    vector<Point> points = original_points;
    
    // BẮT BUỘC: Sort trước khi đưa vào chia để trị
    sort(points.begin(), points.end(), comparePoints);
    
    vector<Point> hull = divideAndConquerHull(points);
    
    // ==========================================
    // CAU B: In bao lồi và cạnh nhỏ nhất
    // ==========================================
    cout << "--- CAU B ---" << "\n";
    cout << "Cac dinh cua bao loi gom: ";
    for (const auto& p : hull) {
        cout << "{" << p.x << ", " << p.y << "} ";
    }
    cout << "\n";
    
    // Tìm chiều dài cạnh nhỏ nhất
    double minEdge = realDist(hull[0], hull.back());
    for (size_t i = 0; i < hull.size() - 1; i++) {
        double d = realDist(hull[i], hull[i+1]);
        if (d < minEdge) {
            minEdge = d;
        }
    }
    cout << "Chieu dai canh nho nhat cua bao loi: " << fixed << setprecision(2) << minEdge << "\n\n";

    // ==========================================
    // CAU C: In các điểm nằm bên trong
    // ==========================================
    cout << "--- CAU C ---" << "\n";
    vector<Point> inside_points;
    for (const auto& p : original_points) { // Xét trên mảng gốc chưa sort
        bool is_hull_vertex = false;
        for (const auto& h : hull) {
            if (p == h) {
                is_hull_vertex = true;
                break;
            }
        }
        if (!is_hull_vertex) {
            inside_points.push_back(p);
        }
    }
    
    cout << "So luong diem nam ben trong bao loi: " << inside_points.size() << " diem.\n";
    cout << "Liet ke cac diem: ";
    for (const auto& p : inside_points) {
        cout << "{" << p.x << ", " << p.y << "} ";
    }
    cout << "\n";

    return 0;
}