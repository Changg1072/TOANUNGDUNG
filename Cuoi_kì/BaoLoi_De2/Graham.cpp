#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iomanip>

using namespace std;

// Bổ sung toán tử == để thuận tiện kiểm tra điểm nằm trong/ngoài
struct Point { 
    double x, y; 
    
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

Point pivot;

double crossProduct(Point O, Point A, Point B) {
    return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
}

double dist(Point p1, Point p2) {
    return (p1.x - p2.x)*(p1.x - p2.x) + (p1.y - p2.y)*(p1.y - p2.y);
}

// Bổ sung: Hàm tính khoảng cách thực tế (để tìm cạnh nhỏ nhất)
double realDist(Point p1, Point p2) {
    return sqrt(dist(p1, p2));
}

bool polarOrder(Point p1, Point p2) {
    double cp = crossProduct(pivot, p1, p2);
    if (cp == 0) return dist(pivot, p1) < dist(pivot, p2);
    return cp > 0;
}

// 3. Thuật toán Graham Scan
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

    // Lọc các điểm thẳng hàng, chỉ giữ lại điểm xa pivot nhất
    vector<Point> filtered_pts;
    filtered_pts.push_back(pts[0]);
    for (int i = 1; i < n; i++) {
        while (i < n - 1 && crossProduct(pivot, pts[i], pts[i+1]) == 0) {
            i++;
        }
        filtered_pts.push_back(pts[i]);
    }

    vector<Point> hull = {filtered_pts[0], filtered_pts[1], filtered_pts[2]};
    for (size_t i = 3; i < filtered_pts.size(); i++) {
        while (hull.size() > 1 && crossProduct(hull[hull.size() - 2], hull.back(), filtered_pts[i]) <= 0) {
            hull.pop_back();
        }
        hull.push_back(filtered_pts[i]);
    }
    return hull;
}

int main() {
    // Tập 10 điểm từ đề bài
    vector<Point> points = {
        {6, 2}, {8, 3}, {4, 10}, {3, 5}, {16, 5},
        {9, 7}, {11, 6}, {10, 12}, {8, 9}, {7, 6}
    };
    
    vector<Point> hull = grahamScan(points);
    
    // ==========================================
    // CAU B: In bao lồi và cạnh nhỏ nhất
    // ==========================================
    cout << "--- CAU B ---" << "\n";
    cout << "Cac dinh cua bao loi: ";
    for (const auto& p : hull) {
        cout << "{" << p.x << ", " << p.y << "} ";
    }
    cout << "\n";
    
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