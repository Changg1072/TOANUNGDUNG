#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

struct Point { double x, y; };

Point pivot;

// Hàm tính tích có hướng
double crossProduct(Point O, Point A, Point B) {
    return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
}

// Hàm tính bình phương khoảng cách
double dist(Point p1, Point p2) {
    return (p1.x - p2.x)*(p1.x - p2.x) + (p1.y - p2.y)*(p1.y - p2.y);
}

// Hàm so sánh góc cực
bool polarOrder(Point p1, Point p2) {
    double cp = crossProduct(pivot, p1, p2);
    if (cp == 0) return dist(pivot, p1) < dist(pivot, p2);
    return cp > 0;
}

// Hàm xác định bao lồi (Graham Scan)
vector<Point> grahamScan(vector<Point> pts) {
    int n = pts.size();
    if (n < 3) return pts;

    int minY = 0;
    for (int i = 1; i < n; i++) {
        if (pts[i].y < pts[minY].y || (pts[i].y == pts[minY].y && pts[i].x < pts[minY].x))
            minY = i;
    }
    swap(pts[0], pts[minY]);
    pivot = pts[0];

    sort(pts.begin() + 1, pts.end(), polarOrder);

    vector<Point> hull = {pts[0], pts[1], pts[2]};
    for (int i = 3; i < n; i++) {
        while (hull.size() > 1 && crossProduct(hull[hull.size() - 2], hull.back(), pts[i]) <= 0) {
            hull.pop_back();
        }
        hull.push_back(pts[i]);
    }
    return hull;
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
    
    // Gọi hàm xác định bao lồi
    vector<Point> hull = grahamScan(points);
    
    // In kết quả
    cout << "Cac dinh cua bao loi gom: ";
    for (const auto& p : hull) {
        cout << "(" << p.x << ", " << p.y << ") ";
    }
    cout << "\n";
    cout << "So dinh bao loi: " << hull.size() << "\n";
    cout << "Dien tich bao loi tim duoc: " << polygonArea(hull) << "\n";
    
    return 0;
}