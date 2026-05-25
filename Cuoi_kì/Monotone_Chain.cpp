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

// 1. Thuật toán Monotone Chain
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
    vector<Point> points = {
        {0, 0}, {10, 0}, {10, 10}, {0, 10}, {2, 2}, {3, 4}, {5, 5}, {6, 3}, 
        {7, 8}, {4, 7}, {8, 2}, {2, 8}, {5, 1}, {1, 5}, {9, 5}, {5, 9}, {3, 3}, {7, 7}
    };
    
    vector<Point> hull = monotoneChain(points);
    cout << "So dinh bao loi: " << hull.size() << "\n";
    cout << "Dien tich bao loi: " << polygonArea(hull) << "\n";
    return 0;
}