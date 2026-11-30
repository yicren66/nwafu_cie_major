#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

// 被积函数：指数拟合函数 f(x) = 0.0132 * exp(0.0042x)
double f(double x) {
    return 0.0472 * exp(0.0044 * x);
}

// 复合梯形公式
// A: 积分下限, B: 积分上限, n: 子区间数量
double compositeTrapezoid(double A, double B, int n) {
    double h = (B - A) / n;  // 步长
    double sum = 0.0;
    
    // 计算中间节点的函数值之和（乘2）
    for (int k = 1; k < n; ++k) {
        double x = A + k * h;
        sum += f(x);
    }
    sum *= 2;
    
    // 加上首尾节点的函数值
    sum += f(A) + f(B);
    
    // 乘以步长的一半
    return (h / 2) * sum;
}

// 复合辛普森公式（要求n为偶数）
// A: 积分下限, B: 积分上限, n: 子区间数量（必须为偶数）
double compositeSimpson(double A, double B, int n) {
    if (n % 2 != 0) {
        cerr << "Error: n must be even for Simpson's rule." << endl;
        return -1;  // 错误返回
    }
    
    double h = (B - A) / n;  // 步长
    double sum = 0.0;
    
    // 计算奇数下标节点（乘4）和偶数下标节点（乘2）
    for (int k = 1; k < n; ++k) {
        double x = A + k * h;
        if (k % 2 == 1) {  // 奇数项（1,3,5...）
            sum += 4 * f(x);
        } else {  // 偶数项（2,4,6...）
            sum += 2 * f(x);
        }
    }
    
    // 加上首尾节点的函数值
    sum += f(A) + f(B);
    
    // 乘以步长的1/3
    return (h / 3) * sum;
}

int main() {
    double A = 100.0;   // 积分下限
    double B = 1000.0;  // 积分上限
    int nList[] = {10, 20, 50};  // 子区间数量
    int len = sizeof(nList) / sizeof(nList[0]);
    
    // 输出表头
    cout << fixed << setprecision(4);
    cout << "子区间数量n | 复合梯形公式结果 | 复合辛普森公式结果" << endl;
    cout << "-----------------------------------------" << endl;
    
    // 计算并输出结果
    for (int i = 0; i < len; ++i) {
        int n = nList[i];
        double trapResult = compositeTrapezoid(A, B, n);
        double simpResult = compositeSimpson(A, B, n);
        cout << setw(12) << n << " | " 
             << setw(18) << trapResult << " | " 
             << setw(20) << simpResult << endl;
    }
    
    return 0;
}