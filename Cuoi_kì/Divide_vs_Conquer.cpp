#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

struct Point { double x, y; };

bool comparePoints(Point p1, Point p2) {
    return p1.x < p2.x || (p1.x == p2.x && p1.y < p2.y);
}

double crossProduct(Point O, Point A, Point B) {
    return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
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

double polygonArea(const vector<Point>& hull) {
    double area = 0.0;
    int n = hull.size();
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        area += (hull[i].x * hull[j].y) - (hull[j].x * hull[i].y);
    }
    return abs(area) / 2.0;
}

// BẮT BUỘC PHẢI CÓ HÀM NÀY ĐỂ KHÔNG BỊ LỖI WinMain
int main() {
    vector<Point> points = {
        {0, 0}, {10, 0}, {10, 10}, {0, 10}, {2, 2}, {3, 4}, {5, 5}, {6, 3}, 
        {7, 8}, {4, 7}, {8, 2}, {2, 8}, {5, 1}, {1, 5}, {9, 5}, {5, 9}, {3, 3}, {7, 7}
    };
    
    // Sort trước khi đưa vào chia để trị
    sort(points.begin(), points.end(), comparePoints);
    
    vector<Point> hull = divideAndConquerHull(points);
    cout << "So dinh bao loi: " << hull.size() << "\n";
    cout << "Dien tich bao loi: " << polygonArea(hull) << "\n";
    
    return 0;
}