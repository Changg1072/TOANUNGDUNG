#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iomanip>

using namespace std;

// Bổ sung toán tử == để dễ dàng kiểm tra điểm nằm trong/ngoài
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

// 1. Thuật toán Monotone Chain (Giữ nguyên code của bạn)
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

int main() {
    // Tập 10 điểm từ đề bài
    vector<Point> points = {
        {6, 2}, {8, 3}, {4, 10}, {3, 5}, {16, 5}, 
        {9, 7}, {11, 6}, {10, 12}, {8, 9}, {7, 6}
    };
    
    vector<Point> hull = monotoneChain(points);
    
    // ==========================================
    // CAU B: In bao lồi và cạnh nhỏ nhất
    // ==========================================
    cout << "--- CAU B ---" << "\n";
    cout << "Cac dinh cua bao loi gom: ";
    for (const auto& p : hull) {
        cout << "{" << p.x << ", " << p.y << "} ";
    }
    cout << "\n";
    
    // Tìm chiều dài cạnh nhỏ nhất (xét cả cạnh nối đỉnh cuối và đỉnh đầu)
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
    
    cout << "So luong diem nam ben trong bao loi: " << inside_points.size() << " diem.\n";
    cout << "Liet ke cac diem: ";
    for (const auto& p : inside_points) {
        cout << "{" << p.x << ", " << p.y << "} ";
    }
    cout << "\n";

    return 0;
}