package BaiTap;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;

class Point {
    int x, y;

    public Point(int x, int y) {
        this.x = x;
        this.y = y;
    }

    @Override
    public String toString() {
        return "(" + x + ", " + y + ")";
    }
}

public class JarvisMarch {

    // Hàm kiểm tra hướng của bộ 3 điểm (p, q, r)
    // Trả về > 0 nếu ngược chiều kim đồng hồ (Counter-Clockwise)
    // Trả về < 0 nếu cùng chiều kim đồng hồ (Clockwise)
    // Trả về 0 nếu thẳng hàng (Collinear)
    private static int crossProduct(Point p, Point q, Point r) {
        return (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
    }

    // Hàm tính bình phương khoảng cách giữa 2 điểm p1 và p2
    private static int distSq(Point p1, Point p2) {
        return (p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y);
    }

    // Thuật toán Jarvis's March tìm bao lồi
    public static List<Point> findConvexHull(List<Point> points) {
        int n = points.size();
        List<Point> hull = new ArrayList<>();
        if (n < 3) return hull; // Cần ít nhất 3 điểm để tạo đa giác

        // Bước 1: Tìm điểm ngoài cùng bên trái (leftmost)
        int l = 0;
        for (int i = 1; i < n; i++) {
            if (points.get(i).x < points.get(l).x || 
               (points.get(i).x == points.get(l).x && points.get(i).y < points.get(l).y)) {
                l = i;
            }
        }

        // Bước 2: Bắt đầu quá trình "gói quà"
        int p = l, q;
        do {
            hull.add(points.get(p));
            q = (p + 1) % n;

            // Kiểm tra tất cả các điểm để tìm điểm q xa nhất về bên phải
            for (int i = 0; i < n; i++) {
                int orientation = crossProduct(points.get(p), points.get(i), points.get(q));
                
                // Nếu điểm i tạo ra hướng ngược chiều kim đồng hồ tốt hơn q, hoặc
                // Nếu i, p, q thẳng hàng nhưng i xa p hơn q
                if (orientation < 0 || (orientation == 0 && distSq(points.get(p), points.get(i)) > distSq(points.get(p), points.get(q)))) {
                    q = i;
                }
            }
            p = q;
        } while (p != l); // Lặp lại cho đến khi quay về điểm neo ban đầu

        return hull;
    }

    // Hàm tính diện tích đa giác (Shoelace Formula)
    public static double calculateArea(List<Point> hull) {
        double area = 0.0;
        int n = hull.size();
        
        for (int i = 0; i < n; i++) {
            Point p1 = hull.get(i);
            Point p2 = hull.get((i + 1) % n); // Điểm cuối nối với điểm đầu
            
            area += (p1.x * p2.y) - (p2.x * p1.y);
        }
        return Math.abs(area) / 2.0;
    }

    public static void main(String[] args) {
        int n = 15; // Khởi tạo số điểm n >= 15
        List<Point> points = new ArrayList<>();
        Random rand = new Random();

        // Sinh n điểm ngẫu nhiên với tọa độ từ 0 đến 50
        System.out.println("Danh sách " + n + " điểm đầu vào:");
        for (int i = 0; i < n; i++) {
            Point pt = new Point(rand.nextInt(51), rand.nextInt(51));
            points.add(pt);
            System.out.print(pt + " ");
        }
        System.out.println("\n");

        // Tìm bao lồi
        List<Point> convexHull = findConvexHull(points);

        System.out.println("Các đỉnh của Bao lồi (theo thứ tự ngược chiều kim đồng hồ):");
        for (Point p : convexHull) {
            System.out.println(p);
        }

        // Tính và in ra diện tích
        double area = calculateArea(convexHull);
        System.out.println("\nDiện tích của bao lồi là: " + area);
    }
}