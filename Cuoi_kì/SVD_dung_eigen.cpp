#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <Eigen/Dense>

using namespace std;
using namespace Eigen;

// Nhân hai ma trận
vector<vector<double>> multiply(const vector<vector<double>> &A, const vector<vector<double>> &B)
{
    int m = A.size();
    int n = B[0].size();
    int p = B.size();
    vector<vector<double>> C(m, vector<double>(n, 0));
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            for (int k = 0; k < p; k++)
                C[i][j] += A[i][k] * B[k][j];
    return C;
}

// Chuyển vị ma trận
vector<vector<double>> transpose(const vector<vector<double>> &A)
{
    int m = A.size();
    int n = A[0].size();
    vector<vector<double>> AT(n, vector<double>(m));
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            AT[j][i] = A[i][j];
    return AT;
}

MatrixXd toEigen(const vector<vector<double>> &A)
{
    int m = A.size();
    int n = A[0].size();
    MatrixXd res(m, n);
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            res(i, j) = A[i][j];
    return res;
}

void performSVD(const vector<vector<double>> &A_std, double epsilon)
{
    int m = A_std.size();
    int n = A_std[0].size();

    // Chuyển sang ma trận Eigen để tính
    MatrixXd A = toEigen(A_std);

    // At * A
    vector<vector<double>> AT = transpose(A_std);
    vector<vector<double>> AtA = multiply(AT, A_std);

    // Trị riêng và vector riêng của AtA
    SelfAdjointEigenSolver<MatrixXd> solver(toEigen(AtA));

    // V^T
    VectorXd eigenValues = solver.eigenvalues().reverse();
    MatrixXd V = solver.eigenvectors().rowwise().reverse();

    // Sigma
    vector<double> sigma(n);
    for (int i = 0; i < n; i++)
    {
        sigma[i] = sqrt(max(0.0, eigenValues[i]));
    }

    // U: ui = (1/sigma_i) * A * vi
    MatrixXd U = MatrixXd::Zero(m, n);
    for (int j = 0; j < n; j++)
    {
        if (sigma[j] > epsilon)
        {
            U.col(j) = (A * V.col(j)) / sigma[j];
        }
    }

    cout << fixed << setprecision(3);
    cout << "Ma tran U:" << endl
         << U << endl;

    MatrixXd Sigma = MatrixXd::Zero(n, n);
    for (int i = 0; i < n; i++)
    {
        Sigma(i, i) = sigma[i];
    }
    cout << "\nMa tran Sigma:" << endl
         << Sigma << endl;

    cout << "\nMa tran V^T:" << endl;
    cout << V.transpose() << endl;
}

int main()
{
    vector<vector<double>> A = {
        {-3, 0},
        {0, 0}};
    double epsilon = 1e-9;

    performSVD(A, epsilon);

    return 0;
}