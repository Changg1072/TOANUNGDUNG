#include <iostream>
#include <algorithm>
#include <cmath>
using namespace std;

long long cross(int x[], int y[], int a, int b, int c)
{
    return 1LL * (x[b] - x[a]) * (y[c] - y[a])
         - 1LL * (y[b] - y[a]) * (x[c] - x[a]);
}

double areaHull(int x[], int y[], int hull[], int k)
{
    double area = 0;
    for (int i = 0; i < k; i++)
    {
        int j = (i + 1) % k;
        area += x[hull[i]] * y[hull[j]] - x[hull[j]] * y[hull[i]];
    }
    return abs(area) / 2.0;
}

int MonotoneChain(int x[], int y[], int n, int hull[])
{
    int a[n];
    for (int i = 0; i < n; i++) a[i] = i;

    sort(a, a + n, [&](int i, int j)
    {
        return x[i] < x[j] || (x[i] == x[j] && y[i] < y[j]);
    });

    int k = 0;

    for (int i = 0; i < n; i++)
    {
        while (k >= 2 && cross(x, y, hull[k-2], hull[k-1], a[i]) <= 0)
            k--;
        hull[k++] = a[i];
    }

    int t = k + 1;
    for (int i = n - 2; i >= 0; i--)
    {
        while (k >= t && cross(x, y, hull[k-2], hull[k-1], a[i]) <= 0)
            k--;
        hull[k++] = a[i];
    }

    k--;
    return k;
}

int Jarvis(int x[], int y[], int n, int hull[])
{
    int left = 0;
    for (int i = 1; i < n; i++)
        if (x[i] < x[left] || (x[i] == x[left] && y[i] < y[left]))
            left = i;

    int p = left, k = 0;

    do {
        hull[k++] = p;
        int q = (p + 1) % n;

        for (int i = 0; i < n; i++)
        {
            if (cross(x, y, p, q, i) < 0)
                q = i;
        }

        p = q;

    } while (p != left);

    return k;
}

int Graham(int x[], int y[], int n, int hull[])
{
    int a[n];
    for (int i = 0; i < n; i++) a[i] = i;

    sort(a, a + n, [&](int i, int j)
    {
        return y[i] < y[j] || (y[i] == y[j] && x[i] < x[j]);
    });

    int p0 = a[0];

    sort(a + 1, a + n, [&](int i, int j)
    {
        long long c = cross(x, y, p0, i, j);
        if (c == 0)
        {
            long long d1 = 1LL*(x[i]-x[p0])*(x[i]-x[p0]) + 1LL*(y[i]-y[p0])*(y[i]-y[p0]);
            long long d2 = 1LL*(x[j]-x[p0])*(x[j]-x[p0]) + 1LL*(y[j]-y[p0])*(y[j]-y[p0]);
            return d1 < d2;
        }
        return c > 0;
    });

    int k = 0;

    for (int i = 0; i < n; i++)
    {
        while (k >= 2 && cross(x, y, hull[k-2], hull[k-1], a[i]) <= 0)
            k--;
        hull[k++] = a[i];
    }

    return k;
}

double DivideAndConquer(int x[], int y[], int n)
{
    int hull[n];
    int k = MonotoneChain(x, y, n, hull);
    return areaHull(x, y, hull, k);
}

double minDistance(int x[], int y[], int n, int hull[], int k)
{
    bool onHull[n] = {false};

    for (int i = 0; i < k; i++)
        onHull[hull[i]] = true;

    double ans = 1e18;

    for (int i = 0; i < n; i++)
    {
        if (onHull[i]) continue;

        for (int j = i + 1; j < n; j++)
        {
            if (onHull[j]) continue;

            double d = sqrt(1.0*(x[i]-x[j])*(x[i]-x[j]) +
                            1.0*(y[i]-y[j])*(y[i]-y[j]));
            ans = min(ans, d);
        }
    }

    return ans;
}

int main()
{
    int n;
    cout << "Nhap so diem: ";
    cin >> n;

    int x[n], y[n];
    for (int i = 0; i < n; i++)
    {
        cout << "Diem " << i + 1 << ": ";
        cin >> x[i] >> y[i];
    }

    int hull[n];

    int k1 = MonotoneChain(x, y, n, hull);
    cout << "Monotone: " << areaHull(x, y, hull, k1) << endl;

    int k2 = Jarvis(x, y, n, hull);
    cout << "Jarvis: " << areaHull(x, y, hull, k2) << endl;

    int k3 = Graham(x, y, n, hull);
    cout << "Graham: " << areaHull(x, y, hull, k3) << endl;

    cout << "Divide&Conquer: " << DivideAndConquer(x, y, n) << endl;

    int k = MonotoneChain(x, y, n, hull);
    cout << "Min Distance (inside): " << minDistance(x, y, n, hull, k) << endl;

    return 0;
}