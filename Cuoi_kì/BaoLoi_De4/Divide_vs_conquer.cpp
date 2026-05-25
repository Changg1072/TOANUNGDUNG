#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iomanip> // Thêm thư viện để làm tròn số

using namespace std;

// Bổ sung toán tử == để dễ dàng so sánh các điểm với nhau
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

// Hàm hỗ trợ để merge (Sử dụng logic Monotone Chain)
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

double polygonArea(const vector<Point>& hull) {
    double area = 0.0;
    int n = hull.size();
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        area += (hull[i].x * hull[j].y) - (hull[j].x * hull[i].y);
    }
    return abs(area) / 2.0;
}

int main() {
    // Lưu lại danh sách gốc để lát nữa in câu C đúng thứ tự
    vector<Point> original_points = {
        {3,5}, {6,8}, {9,10}, {11,2}, {4,9}, {7,8}, {9,9}, 
        {10,3}, {11,15}, {34,5}, {32,1}, {25,10}, {18,8}, {7,18}, {10,14}
    };
    
    // Copy ra một mảng để chạy thuật toán (vì D&C yêu cầu mảng phải bị sort)
    vector<Point> points = original_points; 
    
    // Sort trước khi đưa vào chia để trị
    sort(points.begin(), points.end(), comparePoints);
    
    vector<Point> hull = divideAndConquerHull(points);
    
    // ==========================================
    // TRẢ LỜI CÂU B
    // ==========================================
    cout << "--- CAU B ---" << "\n";
    cout << "[Divide & Conquer] So dinh bao loi: " << hull.size() << "\n";
    cout << "Cac dinh cua bao loi: ";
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
    cout << "Chieu dai canh nho nhat: " << fixed << setprecision(2) << minEdge << "\n\n";

    // ==========================================
    // TRẢ LỜI CÂU C
    // ==========================================
    cout << "--- CAU C ---" << "\n";
    vector<Point> inside_points;
    for (const auto& p : original_points) { // Duyệt trên mảng gốc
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
    
    cout << "So luong diem nam ben trong: " << inside_points.size() << "\n";
    cout << "Liet ke cac diem: ";
    for (const auto& p : inside_points) {
        cout << "{" << p.x << ", " << p.y << "} ";
    }
    cout << "\n\n";

    // ==========================================
    // TÍNH TOÁN BỔ SUNG
    // ==========================================
    cout << "--- THONG TIN BO SUNG ---" << "\n";
    cout << "Dien tich bao loi: " << polygonArea(hull) << "\n";

    return 0;
}