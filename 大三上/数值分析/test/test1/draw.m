% 1. 定义数据
n = [100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600, 650, 700, 750, 800, 850, 900, 950, 1000];
t = [0.0203, 0.0699, 0.1093, 0.1654, 0.2372, 0.2778, 0.3606, 0.5021, 0.6303, 0.7217, 0.9090, 1.0045, 1.1509, 1.3135, 1.5415, 1.6810, 1.8527, 2.1681, 2.3184];

% 2. 创建图形并绘制数据
fig = figure; % 创建图形并获取其句柄
plot(n, t, 'b-o', 'LineWidth', 1.5, 'MarkerSize', 6, 'MarkerFaceColor', 'b');

% 3. 添加标题和坐标轴标签
title('运行时间 vs 输入规模');
xlabel('输入规模 n');
ylabel('运行时间 t (ms)');

% 4. 设置网格和坐标轴范围
grid on;
xlim([min(n)-50, max(n)+50]); % x轴范围稍微扩展一点
ylim([0, max(t)*1.1]); % y轴从0开始，顶部留10%空间

% 5. 可选：拟合多项式趋势线（二次拟合）
p = polyfit(n, t, 2);
hold on;
trend = polyval(p, n);
plot(n, trend, 'r--', 'LineWidth', 2);
legend('实际数据', '二次拟合趋势线', 'Location', 'northwest');
hold off;

% --- 新增部分：设置图形铺满整个PDF页面 ---

% 定义PDF页面的尺寸（单位：英寸）
% 你可以在这里修改为你需要的任何尺寸，例如 [7 5] 代表宽7英寸，高5英寸
page_width_inches = 8.5;
page_height_inches = 11;

% 设置图形的纸张属性
set(fig, 'PaperUnits', 'inches'); % 设置单位为英寸
set(fig, 'PaperSize', [page_width_inches, page_height_inches]); % 设置纸张大小
set(fig, 'PaperPositionMode', 'manual'); % 手动控制页面上的图形位置和大小
% 将图形位置设置为与纸张大小完全相同，实现铺满效果
set(fig, 'PaperPosition', [0, 0, page_width_inches, page_height_inches]);

% 6. 将图形保存为PDF文件
% -dpdf 指定保存为PDF格式
% -r300 设置分辨率为300 DPI，确保图像清晰
% -bestfit 选项可以确保图形在指定区域内最大化显示
print(fig, 'performanceplot_fullpage.pdf', '-dpdf', '-r300', '-bestfit');

disp('PDF已保存为 performanceplot_fullpage.pdf');