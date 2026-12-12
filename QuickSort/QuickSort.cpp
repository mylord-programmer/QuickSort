#include <iostream>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <random>
#include <string>
#include "QuickSort.h"

namespace {
    constexpr int kMaxSize = 768;
    constexpr int kBatch = 256;
    constexpr int kRepeats = 7;

    // Статические массивы, чтобы не занимать много места в стеке Windows.
    int source[kBatch][kMaxSize];
    int work[kBatch][kMaxSize];

    struct Less {
        bool operator()(const int& a, const int& b) const { return a < b; }
    };

    // Измеряем только сортировку. Подготовка данных и проверка вне таймера.
    double Measure(int n, bool quick) {
        for (int i = 0; i < kBatch; ++i) {
            for (int j = 0; j < n; ++j) {
                work[i][j] = source[i][j];
            }
        }

        auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < kBatch; ++i) {
            if (quick) {
                quick_sort::QuickSort(work[i], work[i] + n, Less{}, 1);
            }
            else {
                quick_sort::InsertionSort(work[i], work[i] + n, Less{});
            }
        }
        auto finish = std::chrono::steady_clock::now();

        for (int i = 0; i < kBatch; ++i) {
            for (int j = 1; j < n; ++j) {
                if (work[i][j - 1] > work[i][j]) {
                    std::cerr << "Sorting failed!\n";
                    return -1;
                }
            }
        }
        // Среднее время одной сортировки, в наносекундах.
        return std::chrono::duration<double, std::nano>(finish - start).count() /
            kBatch;
    }

    bool Benchmark() {
        std::ofstream file("quicksort_benchmark.csv");
        if (!file) {
            std::cerr << "Cannot open quicksort_benchmark.csv\n";
            return false;
        }
        file << "size,quicksort_ns,insertion_ns\n" << std::fixed
            << std::setprecision(3);

        // Фиксированный seed дает одинаковые входные данные при повторном запуске.
        std::mt19937 generator(42);
        std::uniform_int_distribution<int> distribution(-10000, 10000);
        int consecutive = 0;
        int suggested = 0;

        int previous_size = 1;
        int before_streak = 0;
        for (int n = 2; n <= kMaxSize; n += (n < 128 ? 1 : 8)) {
            double quick_total = 0;
            double insertion_total = 0;
            for (int repeat = 0; repeat < kRepeats; ++repeat) {
                for (int i = 0; i < kBatch; ++i) {
                    for (int j = 0; j < n; ++j) {
                        source[i][j] = distribution(generator);
                    }
                }
                // Чередуем порядок замеров; обе сортировки получают одинаковые данные.
                double quick_time;
                double insertion_time;
                if (repeat % 2 == 0) {
                    quick_time = Measure(n, true);
                    insertion_time = Measure(n, false);
                }
                else {
                    insertion_time = Measure(n, false);
                    quick_time = Measure(n, true);
                }
                if (quick_time < 0 || insertion_time < 0) {
                    return false;
                }
                quick_total += quick_time;
                insertion_total += insertion_time;
            }
            double quick_mean = quick_total / kRepeats;
            double insertion_mean = insertion_total / kRepeats;
            file << n << ',' << quick_mean << ',' << insertion_mean << '\n';

            // Ищем начало участка из пяти размеров, где QuickSort быстрее.
            // Это простой способ не выбирать порог по одному шумному замеру.
            if (n >= 8 && quick_mean < insertion_mean) {
                if (consecutive == 0) {
                    before_streak = previous_size;
                }
                ++consecutive;
            }
            else {
                consecutive = 0;
            }
            if (suggested == 0 && consecutive == 5) {
                suggested = before_streak;  // Последний размер перед этим участком.
            }
            previous_size = n;
        }
        if (!file) {
            std::cerr << "Cannot write benchmark results\n";
            return false;
        }
        std::cout << "Saved quicksort_benchmark.csv\n";
        if (suggested > 0) {
            std::cout << "Suggested insertion threshold: " << suggested << '\n';
            std::cout << "Check the graph and update kInsertionThreshold in QuickSort.h.\n";
        }
        else {
            std::cout << "No sustained crossover found. Inspect graph / extend kMaxSize.\n";
        }
        return true;
    }
}  // namespace

int main() {
    int a[] = { 7, 2, 9, 2, -3, 10, 0 };
    ::sort(a, a + 7, Less{});
    std::cout << "Sorted integers: ";
    for (int value : a) {
        std::cout << value << ' ';
    }
    std::cout << '\n';

    std::string words[] = { "pear", "apple", "banana" };
    ::sort(words, words + 3,
        [](const std::string& a, const std::string& b) { return a < b; });
    std::cout << "Sorted strings: ";
    for (const auto& word : words) {
        std::cout << word << ' ';
    }
    std::cout << "\nRunning benchmark (use Release x64)...\n";
    return Benchmark() ? 0 : 1;
}


// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
