#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iomanip>

using namespace std;

struct Point { 
    double x, y; 
    
    // Bổ sung toán tử so sánh để kiểm tra điểm có thuộc bao lồi không
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

Point pivot;

double crossProduct(Point O, Point A, Point B) {
    return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
}

// Trả về bình phương khoảng cách (để so sánh góc cực)
double dist(Point p1, Point p2) {
    return (p1.x - p2.x)*(p1.x - p2.x) + (p1.y - p2.y)*(p1.y - p2.y);
}

// Bổ sung: Trả về khoảng cách thực tế (để tìm cạnh nhỏ nhất)
double realDist(Point p1, Point p2) {
    return sqrt(dist(p1, p2));
}

bool polarOrder(Point p1, Point p2) {
    double cp = crossProduct(pivot, p1, p2);
    if (cp == 0) return dist(pivot, p1) < dist(pivot, p2);
    return cp > 0;
}

// 3. Thuật toán Graham Scan (Giữ nguyên cấu trúc của bạn)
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

    // Xử lý điểm thẳng hàng: Loại bỏ điểm gần, giữ lại điểm xa nhất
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
    // Thay đổi dữ liệu thành 15 điểm từ đề bài của bạn
    vector<Point> points = {
        {3,5}, {6,8}, {9,10}, {11,2}, {4,9}, {7,8}, {9,9}, 
        {10,3}, {11,15}, {34,5}, {32,1}, {25,10}, {18,8}, {7,18}, {10,14}
    };
    
    vector<Point> hull = grahamScan(points);
    
    // ==========================================
    // TRẢ LỜI CÂU B
    // ==========================================
    cout << "--- CAU B ---" << "\n";
    cout << "[Graham Scan] So dinh bao loi: " << hull.size() << "\n";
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
    // TÍNH TOÁN BỔ SUNG (Từ code gốc của bạn)
    // ==========================================
    cout << "--- THONG TIN BO SUNG ---" << "\n";
    cout << "Dien tich bao loi: " << polygonArea(hull) << "\n";

    return 0;
}