#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iomanip> // Dùng để làm tròn số

using namespace std;

// Cấu trúc Point bổ sung toán tử == để thuận tiện so sánh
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

// Hàm tính khoảng cách thực tế (để tìm cạnh nhỏ nhất)
double realDist(Point p1, Point p2) {
    return sqrt((p1.x - p2.x)*(p1.x - p2.x) + (p1.y - p2.y)*(p1.y - p2.y));
}

// 1. Thuật toán Monotone Chain (Chuỗi đơn điệu) - Nguyên bản code của bạn
vector<Point> monotoneChain(vector<Point> pts) {
    int n = pts.size(), k = 0;
    if (n <= 3) return pts;
    vector<Point> hull(2 * n);
    sort(pts.begin(), pts.end(), comparePoints);

    for (int i = 0; i < n; ++i) { // Nửa dưới
        while (k >= 2 && crossProduct(hull[k - 2], hull[k - 1], pts[i]) <= 0) k--;
        hull[k++] = pts[i];
    }
    for (int i = n - 2, t = k + 1; i >= 0; i--) { // Nửa trên
        while (k >= t && crossProduct(hull[k - 2], hull[k - 1], pts[i]) <= 0) k--;
        hull[k++] = pts[i];
    }
    hull.resize(k - 1);
    return hull;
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
    // 15 điểm đầu vào từ đề bài
    vector<Point> points = {
        {3,5}, {6,8}, {9,10}, {11,2}, {4,9}, {7,8}, {9,9}, 
        {10,3}, {11,15}, {34,5}, {32,1}, {25,10}, {18,8}, {7,18}, {10,14}
    };
    
    vector<Point> hull = monotoneChain(points);
    
    // ==========================================
    // TRẢ LỜI CÂU B
    // ==========================================
    cout << "--- CAU B ---" << "\n";
    cout << "[Monotone Chain] So dinh bao loi: " << hull.size() << "\n";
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
    for (const auto& p : points) {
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