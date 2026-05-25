#include <iostream>
#include <vector>

using namespace std;

struct Point {
    long long x, y;
};

void swapPoints(Point& a, Point& b) {
    Point temp = a;
    a = b;
    b = temp;
}

long long crossProduct(Point a, Point b, Point c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

long long distSq(Point p1, Point p2) {
    return (p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y);
}

int partition(vector<Point>& arr, int low, int high) {
    Point pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j].x < pivot.x || (arr[j].x == pivot.x && arr[j].y < pivot.y)) {
            i++;
            swapPoints(arr[i], arr[j]);
        }
    }
    swapPoints(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(vector<Point>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

vector<Point> monotoneChain(vector<Point> pts) {
    int n = pts.size();
    if (n <= 2) return pts;
    
    quickSort(pts, 0, n - 1);
    vector<Point> hull;
    
    for (int i = 0; i < n; i++) {
        while (hull.size() >= 2 && crossProduct(hull[hull.size() - 2], hull[hull.size() - 1], pts[i]) <= 0) {
            hull.pop_back();
        }
        hull.push_back(pts[i]);
    }
    
    int t = hull.size();
    for (int i = n - 2; i >= 0; i--) {
        while (hull.size() > t && crossProduct(hull[hull.size() - 2], hull[hull.size() - 1], pts[i]) <= 0) {
            hull.pop_back();
        }
        hull.push_back(pts[i]);
    }
    hull.pop_back();
    return hull;
}

int getRightTangent(const vector<Point>& hull, Point p) {
    int bestIdx = 0;
    for (int i = 1; i < hull.size(); i++) {
        long long cp = crossProduct(p, hull[bestIdx], hull[i]);
        if (cp > 0 || (cp == 0 && distSq(p, hull[i]) > distSq(p, hull[bestIdx]))) {
            bestIdx = i;
        }
    }
    return bestIdx;
}

long long getMin(long long a, long long b) {
    if (a < b) return a;
    return b;
}

vector<Point> chansAlgorithm(vector<Point>& pts) {
    int n = pts.size();
    if (n <= 3) return monotoneChain(pts);

    int firstPointIdx = 0;
    for (int i = 1; i < n; i++) {
        if (pts[i].x < pts[firstPointIdx].x || 
           (pts[i].x == pts[firstPointIdx].x && pts[i].y < pts[firstPointIdx].y)) {
            firstPointIdx = i;
        }
    }

    for (int t = 1; ; t++) {
        long long m_long = 1LL << (1 << t); 
        int m = getMin((long long)n, m_long);

        vector<vector<Point>> subHulls;
        for (int i = 0; i < n; i += m) {
            int endIdx = getMin(n, i + m);
            vector<Point> group(pts.begin() + i, pts.begin() + endIdx);
            subHulls.push_back(monotoneChain(group));
        }

        vector<Point> finalHull;
        Point currentPoint = pts[firstPointIdx];
        finalHull.push_back(currentPoint);

        bool success = false;
        
        for (int step = 0; step < m; step++) {
            Point nextPoint = pts[firstPointIdx]; 
            
            for (int k = 0; k < subHulls.size(); k++) {
                int idx = getRightTangent(subHulls[k], currentPoint);
                Point candidate = subHulls[k][idx];
                
                if (candidate.x == currentPoint.x && candidate.y == currentPoint.y) continue;
                
                if (nextPoint.x == currentPoint.x && nextPoint.y == currentPoint.y) {
                    nextPoint = candidate;
                } else {
                    long long cp = crossProduct(currentPoint, nextPoint, candidate);
                    if (cp > 0 || (cp == 0 && distSq(currentPoint, candidate) > distSq(currentPoint, nextPoint))) {
                        nextPoint = candidate;
                    }
                }
            }
            
            if (nextPoint.x == pts[firstPointIdx].x && nextPoint.y == pts[firstPointIdx].y) {
                success = true;
                break;
            }
            
            currentPoint = nextPoint;
            finalHull.push_back(currentPoint);
        }
        
        if (success) {
            return finalHull;
        }
        
        if (m == n) break;
    }

    return monotoneChain(pts); 
}

int main() {
    int n;
    if (!(cin >> n) || n == 0) return 0;

    vector<Point> pts(n);
    for (int i = 0; i < n; i++) {
        cin >> pts[i].x >> pts[i].y;
    }

    vector<Point> hull = chansAlgorithm(pts);

    cout << "Bao loi:\n";
    for (int i = 0; i < hull.size(); i++) {
        cout << hull[i].x << " " << hull[i].y << "\n";
    }

    return 0;
}