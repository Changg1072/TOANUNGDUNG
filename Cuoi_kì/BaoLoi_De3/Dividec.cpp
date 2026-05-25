#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

struct Point { double x, y; };

// Hàm sắp xếp theo x, nếu x bằng thì sắp xếp theo y
bool comparePoints(Point p1, Point p2) {
    return p1.x < p2.x || (p1.x == p2.x && p1.y < p2.y);
}

// Hàm tính tích có hướng
double crossProduct(Point O, Point A, Point B) {
    return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
}

// Hàm hỗ trợ để merge (sử dụng logic Monotone Chain)
vector<Point> mergeHulls(vector<Point> leftHull, vector<Point> rightHull) {
    vector<Point> combined = leftHull;
    combined.insert(combined.end(), rightHull.begin(), rightHull.end());
    
    int n = combined.size(), k = 0;
    if (n == 0) return {};
    
    vector<Point> hull(2 * n);
    sort(combined.begin(), combined.end(), comparePoints);

    for (int i = 0; i < n; ++i) { // Nửa dưới
        while (k >= 2 && crossProduct(hull[k - 2], hull[k - 1], combined[i]) <= 0) k--;
        hull[k++] = combined[i];
    }
    for (int i = n - 2, t = k + 1; i >= 0; i--) { // Nửa trên
        while (k >= t && crossProduct(hull[k - 2], hull[k - 1], combined[i]) <= 0) k--;
        hull[k++] = combined[i];
    }
    hull.resize(k - 1);
    return hull;
}

// Hàm đệ quy Chia để trị
vector<Point> divideAndConquerHull(vector<Point> pts) {
    if (pts.size() <= 5) return mergeHulls(pts, {}); // Điều kiện dừng
    
    int mid = pts.size() / 2;
    vector<Point> leftHull = divideAndConquerHull(vector<Point>(pts.begin(), pts.begin() + mid));
    vector<Point> rightHull = divideAndConquerHull(vector<Point>(pts.begin() + mid, pts.end()));
    
    return mergeHulls(leftHull, rightHull);
}

// Hàm tính diện tích đa giác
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
    // 10 điểm trong không gian Oxy từ đề bài
    vector<Point> points = {
        {2, 5}, {3, 7}, {4, 3}, {2, 9}, {6, 12}, 
        {7, 16}, {8, 3}, {9, 8}, {10, 7}, {11, 12}
    };
    
    // BẮT BUỘC: Sort trước khi đưa vào hàm chia để trị
    sort(points.begin(), points.end(), comparePoints);
    
    // Gọi hàm xác định bao lồi
    vector<Point> hull = divideAndConquerHull(points);
    
    // In kết quả thực thi
    cout << "Cac dinh cua bao loi gom: ";
    for (const auto& p : hull) {
        cout << "(" << p.x << ", " << p.y << ") ";
    }
    cout << "\n";
    cout << "[Divide & Conquer] So dinh bao loi: " << hull.size() << "\n";
    cout << "Dien tich bao loi tim duoc: " << polygonArea(hull) << "\n";
    
    return 0;
}