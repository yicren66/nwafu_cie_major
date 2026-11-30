#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <iomanip>

void bubbleSort(std::vector<int>& arr) {
    int n = arr.size();
    if (n == 0) return;
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
            }
        }
    }
}
std::vector<int> generateRandomArray(int n, std::mt19937& gen, std::uniform_int_distribution<>& distrib) {
    std::vector<int> arr(n);
    for (int i = 0; i < n; ++i) {
        arr[i] = distrib(gen);
    }
    return arr;
}

int main() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(1, 100000);

    std::cout << "规模 | 时间 | 次数" << std::endl;
    for (int n = 100; n <= 1000; n += 50) {
        long long total_duration_microseconds = 0;
        const int num_runs = 50;

        for (int i = 0; i < num_runs; ++i) {
            std::vector<int> arr = generateRandomArray(n, gen, distrib);
            auto start_time = std::chrono::high_resolution_clock::now();
            bubbleSort(arr);
            auto end_time = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
            total_duration_microseconds += duration.count();
        }

        double avg_duration_milliseconds = static_cast<double>(total_duration_microseconds) / num_runs / 1000.0;
        std::cout << std::left << std::setw(8) << n << " | "
                  << std::fixed << std::setprecision(4) << std::setw(12) << avg_duration_milliseconds << " | "
                  << num_runs << std::endl;
    }
    return 0;
}