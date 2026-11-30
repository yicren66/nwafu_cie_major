#include <iostream>
#include <vector>
#include "eigen-5.0.0/Eigen/Dense"  // 包含Eigen核心矩阵运算

using namespace std;
using namespace Eigen;

/**
 * 计算多项式拟合系数
 * @param x 输入数据x
 * @param y 输入数据y
 * @param degree 多项式次数
 * @return 系数向量 [a0, a1, ..., adegree]
 */
VectorXd polynomialFit(const VectorXd& x, const VectorXd& y, int degree) {
    int n = x.size();  // 数据点数量
    int cols = degree + 1;  // 设计矩阵列数（次数+1）

    MatrixXd A(n, cols);
    for (int i = 0; i < n; ++i) {
        double xi = x(i);
        A(i, 0) = 1.0;  // x^0 项
        for (int j = 1; j < cols; ++j) {
            A(i, j) = A(i, j-1) * xi;  // x^j = x^(j-1) * x
        }
    }

    MatrixXd ATA = A.transpose() * A;  // A^T * A
    VectorXd ATy = A.transpose() * y;  // A^T * y

    VectorXd coeffs = ATA.colPivHouseholderQr().solve(ATy);  // 高效求解器

    return coeffs;
}

int main() {
    VectorXd x(19);
    VectorXd y(19);

    for (int i = 0; i < 19; ++i) {
        x(i) = 100 + 50 * i;
    }

    y << 0.0203, 0.0699, 0.1093, 0.1654, 0.2372, 0.2778, 0.3606, 0.5021, 0.6303,
         0.7217, 0.9090, 1.0045, 1.1509, 1.3135, 1.5415, 1.6810, 1.8527, 2.1681, 2.3184;

    vector<int> degrees = {3, 4, 5};
    for (int deg : degrees) {
        VectorXd coeffs = polynomialFit(x, y, deg);
        cout << deg << "次多项式拟合系数 [a0, a1, ..., a" << deg << "]:" << endl;
        for (int i = 0; i < coeffs.size(); ++i) {
            printf("  a%d = %.10e\n", i, coeffs(i));
        }
        cout << string(80, '-') << endl;
    }

    return 0;
}