# 数值分析（大三上）

[« 返回大三上](../README.md) · [返回仓库首页](../../README.md)

## 📂 目录结构

```text
数值分析/
├── 1-数值计算的误差.ppt                    # 课件
├── 2-插值1.ppt / 2-插值2.ppt               # 插值课件
├── 数值分析习题.docx                        # 习题
├── 计科2303_2023013424_任一驰_数值分析实验报告.pdf
└── test/                                   # C++ 实验代码与绘图脚本
    ├── performance_plot.pdf
    └── test1/
        ├── 5.cpp / 6.cpp / bubblesort.cpp  # C++ 源码
        ├── draw.m / draw.ipynb             # MATLAB & Python 绘图脚本
        └── 图1.pdf ~ 图5.pdf               # 实验结果图
```

## 📋 文件索引

- **课件**：[1-数值计算的误差.ppt](./1-数值计算的误差.ppt) · [2-插值1.ppt](./2-插值1.ppt) · [2-插值2.ppt](./2-插值2.ppt)
- **习题与报告**：[数值分析习题.docx](./数值分析习题.docx) · [数值分析实验报告.pdf](./计科2303_2023013424_任一驰_数值分析实验报告.pdf)
- **实验代码（`test/`）**：[5.cpp](./test/test1/5.cpp) · [6.cpp](./test/test1/6.cpp) · [bubblesort.cpp](./test/test1/bubblesort.cpp) · [draw.m](./test/test1/draw.m) · [draw.ipynb](./test/test1/draw.ipynb)

## 🛠️ 编译与依赖说明

`test/test1/` 中的矩阵计算代码依赖 C++ 线性代数库 **[Eigen](https://eigen.tuxfamily.org/)**。为避免仓库膨胀，原 `eigen-5.0.0/` 目录（1,900+ 文件）及编译产物 `.exe` 已排除。

编译前请自行下载 Eigen 源码并解压至 `test/test1/eigen-5.0.0/`，或在编译命令中通过 `-I` 指定头文件路径，例如：

```bash
g++ -O2 -I /path/to/eigen-5.0.0 test/test1/5.cpp -o 5
```
