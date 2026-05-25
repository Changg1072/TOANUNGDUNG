#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

struct Point { double x, y; };

double crossProduct(Point O, Point A, Point B) {
    return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
}

// 2. Thuật toán Jarvis March
vector<Point> jarvisMarch(vector<Point> pts) {
    int n = pts.size();
    if (n < 3) return pts;
    vector<Point> hull;
    
    int l = 0;
    for (int i = 1; i < n; i++)
        if (pts[i].x < pts[l].x) l = i;

    int p = l, q;
    do {
        hull.push_back(pts[p]);
        q = (p + 1) % n;
        for (int i = 0; i < n; i++) {
            if (crossProduct(pts[p], pts[i], pts[q]) > 0)
                q = i;
        }
        p = q;
    } while (p != l);
    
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
    
    vector<Point> hull = jarvisMarch(points);
    cout << "So dinh bao loi: " << hull.size() << "\n";
    cout << "Dien tich bao loi: " << polygonArea(hull) << "\n";
    return 0;
}