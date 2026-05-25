#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip> // Thư viện dùng để làm tròn số thập phân

using namespace std;

// Cấu trúc Point được bổ sung toán tử == để so sánh điểm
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

// 2. Thuật toán Jarvis March (Giữ nguyên cấu trúc của bạn, thêm an toàn cho l)
vector<Point> jarvisMarch(vector<Point> pts) {
    int n = pts.size();
    if (n < 3) return pts;
    vector<Point> hull;
    
    // Tìm điểm ngoài cùng bên trái (cùng x thì chọn y nhỏ hơn để tránh lỗi)
    int l = 0;
    for (int i = 1; i < n; i++) {
        if (pts[i].x < pts[l].x || (pts[i].x == pts[l].x && pts[i].y < pts[l].y)) {
            l = i;
        }
    }

    int p = l, q;
    do {
        hull.push_back(pts[p]);
        q = (p + 1) % n;
        for (int i = 0; i < n; i++) {
            // Nếu điểm i nằm bên TRÁI đường thẳng p -> q
            if (crossProduct(pts[p], pts[i], pts[q]) > 0) {
                q = i;
            }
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
    // 15 điểm từ đề bài
    vector<Point> points = {
        {3,5}, {6,8}, {9,10}, {11,2}, {4,9}, {7,8}, {9,9}, 
        {10,3}, {11,15}, {34,5}, {32,1}, {25,10}, {18,8}, {7,18}, {10,14}
    };
    
    vector<Point> hull = jarvisMarch(points);
    
    // ==========================================
    // TRẢ LỜI CÂU B
    // ==========================================
    cout << "--- CAU B ---" << "\n";
    cout << "[Jarvis March] So dinh bao loi: " << hull.size() << "\n";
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
        // So sánh các điểm ban đầu với các đỉnh bao lồi
        for (const auto& h : hull) {
            if (p == h) {
                is_hull_vertex = true;
                break;
            }
        }
        // Nếu không phải là đỉnh thì thêm vào danh sách điểm bên trong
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
    // TÍNH TOÁN BỔ SUNG (Giữ lại từ code của bạn)
    // ==========================================
    cout << "--- THONG TIN BO SUNG ---" << "\n";
    cout << "Dien tich bao loi: " << polygonArea(hull) << "\n";

    return 0;
}