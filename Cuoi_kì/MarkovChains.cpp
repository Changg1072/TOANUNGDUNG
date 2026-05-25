#include <iostream>
#include <iomanip>
#include <cmath>
#include <Eigen/Dense>
#include <Eigen/Eigenvalues>

using namespace std;
using namespace Eigen;

#define N 4

// Chỉnh các phần tử rất nhỏ về 0
MatrixXd fixZero(MatrixXd A)
{
    for(int i = 0; i < A.rows(); i++)
    {
        for(int j = 0; j < A.cols(); j++)
        {
            if(fabs(A(i,j)) < 1e-10)
                A(i,j) = 0;
        }
    }

    return A;
}

// Nhân ma trận
MatrixXd multiply(MatrixXd A, MatrixXd B)
{
    MatrixXd rs(A.rows(), B.cols());
    rs.setZero();

    for(int i = 0; i < A.rows(); i++)
    {
        for(int j = 0; j < B.cols(); j++)
        {
            for(int k = 0; k < A.cols(); k++)
            {
                rs(i,j) += A(i,k) * B(k,j);
            }
        }
    }

    return rs;
}
// Tính D^n
MatrixXd PowDiagonal(MatrixXd D, int n)
{
    MatrixXd rs(D.rows(), D.cols());
    rs.setZero();

    for(int i = 0; i < D.rows(); i++)
    {
        rs(i,i) = pow(D(i,i), n);
    }

    return rs;
}

int main()
{
    // Ma trận xác suất chuyển trạng thái
    MatrixXd P(N,N);

    P << 0,    0.75, 0.20, 0.05,
         0.05, 0.20, 0.30, 0.45,
         0.10, 0.40, 0.30, 0.20,
         0,    0.15, 0.30, 0.55;

    cout << "Ma tran P:\n";
    cout << fixed << setprecision(6) << P << endl << endl;

    // Chọn trạng thái ban đầu
    int status;

    cout << "Nhap trang thai ban dau (1->4): ";
    cin >> status;

    MatrixXd pi0(1,N);
    pi0.setZero();

    pi0(0, status - 1) = 1;

    cout << "\nVector pi(0):\n";
    cout << pi0 << endl << endl;

    // Nhập số bước n
    int n;

    cout << "Nhap so timestep n: ";
    cin >> n;
    // Chéo hóa ma trận
    // P = A D A^-1
    EigenSolver<MatrixXd> solver(P);

    // Ma trận trị riêng D
    VectorXd eigenValues = solver.eigenvalues().real();

    MatrixXd D(N,N);
    D.setZero();

    for(int i = 0; i < N; i++)
    {
        D(i,i) = eigenValues(i);
    }
    // Ma trận vector riêng A
    MatrixXd A = solver.eigenvectors().real();

    A = fixZero(A);

    // A^-1
    MatrixXd A_inv = A.inverse();

    A_inv = fixZero(A_inv);

    cout << "P = A * D * A^-1\n\n";

    cout << "Ma tran A:\n";
    cout << A << endl << endl;

    cout << "Ma tran D:\n";
    cout << D << endl << endl;

    cout << "Ma tran A^-1:\n";
    cout << A_inv << endl << endl;

    // Tính D^n
    MatrixXd D_n = PowDiagonal(D, n);

    cout << "Ma tran D^" << n << ":\n";
    cout << D_n << endl << endl;
    // Tính P^n = A D^n A^-1
    MatrixXd P_n;

    P_n = multiply(A, D_n);
    P_n = multiply(P_n, A_inv);

    P_n = fixZero(P_n);

    cout << "Ma tran P^" << n << ":\n";
    cout << P_n << endl << endl;

    // pi(n) = pi(0) * P^n
    MatrixXd result;

    result = multiply(pi0, P_n);

    cout << "pi(" << n << ") = \n";
    cout << result << endl << endl;

    // Phân phối ổn định
    cout << "Phan phoi on dinh xap xi:\n";

    MatrixXd stable = P_n.row(0);

    cout << stable << endl;

    return 0;
}

