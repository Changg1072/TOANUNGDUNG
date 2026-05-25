#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

struct Point { double x, y; };

// Hàm tính tích có hướng
double crossProduct(Point O, Point A, Point B) {
    return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
}

// Hàm xác định bao lồi bằng Jarvis March
vector<Point> jarvisMarch(vector<Point> pts) {
    int n = pts.size();
    if (n < 3) return pts;
    vector<Point> hull;
    
    // Tìm điểm ngoài cùng bên trái
    int l = 0;
    for (int i = 1; i < n; i++) {
        // Bổ sung điều kiện so sánh y để thuật toán an toàn tuyệt đối khi có 2 điểm cùng x
        if (pts[i].x < pts[l].x || (pts[i].x == pts[l].x && pts[i].y < pts[l].y)) {
            l = i;
        }
    }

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
    vector<Point> hull = jarvisMarch(points);
    
    // In kết quả thực thi
    cout << "Cac dinh cua bao loi gom: ";
    for (const auto& p : hull) {
        cout << "(" << p.x << ", " << p.y << ") ";
    }
    cout << "\n";
    cout << "[Jarvis March] So dinh bao loi: " << hull.size() << "\n";
    cout << "Dien tich bao loi tim duoc: " << polygonArea(hull) << "\n";
    
    return 0;
}