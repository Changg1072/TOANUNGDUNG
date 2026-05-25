#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

using namespace std;

// Bổ sung toán tử == để dễ dàng kiểm tra điểm nằm trong/ngoài
struct Point { 
    double x, y; 
    
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

double crossProduct(Point O, Point A, Point B) {
    return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
}

// Bổ sung: Hàm tính khoảng cách thực tế (để tìm cạnh nhỏ nhất)
double realDist(Point p1, Point p2) {
    return sqrt((p1.x - p2.x)*(p1.x - p2.x) + (p1.y - p2.y)*(p1.y - p2.y));
}

// 2. Thuật toán Jarvis March
vector<Point> jarvisMarch(vector<Point> pts) {
    int n = pts.size();
    if (n < 3) return pts;
    vector<Point> hull;
    
    // Tìm điểm xuất phát (ngoài cùng bên trái)
    int l = 0;
    for (int i = 1; i < n; i++) {
        // Cập nhật an toàn: nếu x bằng thì xét y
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

int main() {
    // Tập 10 điểm từ đề bài
    vector<Point> points = {
        {6, 2}, {8, 3}, {4, 10}, {3, 5}, {16, 5}, 
        {9, 7}, {11, 6}, {10, 12}, {8, 9}, {7, 6}
    };
    
    vector<Point> hull = jarvisMarch(points);
    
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