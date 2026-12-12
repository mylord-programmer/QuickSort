#include "pch.h"
#include "../QuickSort/QuickSort.h"
#include <gtest/gtest.h>
#include <algorithm>
#include <vector>
#include <random>
#include <string>

namespace {
    bool Less(int a, int b) { return a < b; }

    // Проверяем результат по эталонной сортировке только в тестах.
    void CheckInts(int* first, int* last) {
        std::vector<int> expected(first, last);
        std::sort(expected.begin(), expected.end());
        ::sort(first, last, Less);
        EXPECT_TRUE(std::equal(first, last, expected.begin(), expected.end()));
    }
}

TEST(QuickSortTest, EmptyRange) {
    int a = 42;
    ::sort(&a, &a, Less);
    EXPECT_EQ(a, 42);
    ::sort(static_cast<int*>(nullptr), static_cast<int*>(nullptr), Less);
}

TEST(QuickSortTest, SingleAndTwoElements) {
    int a[] = { 9, 1 };
    ::sort(a, a + 1, Less);
    EXPECT_EQ(a[0], 9);
    CheckInts(a, a + 2);
}

TEST(QuickSortTest, MixedNumbers) {
    int a[] = { 7, -2, 0, 7, 3, -9, 2 };
    CheckInts(a, a + 7);
}

TEST(QuickSortTest, SortedAndReversed) {
    int a[1000];
    int b[1000];
    for (int i = 0; i < 1000; ++i) {
        a[i] = i;
        b[i] = 1000 - i;
    }
    CheckInts(a, a + 1000);
    CheckInts(b, b + 1000);
}

TEST(QuickSortTest, EqualAndRepeatedValues) {
    int a[1000];
    int b[1000];
    for (int i = 0; i < 1000; ++i) {
        a[i] = 5;
        b[i] = i % 3;
    }
    CheckInts(a, a + 1000);
    CheckInts(b, b + 1000);
}

TEST(QuickSortTest, DescendingComparator) {
    int a[1000];
    for (int i = 0; i < 1000; ++i) {
        a[i] = i;
    }
    ::sort(a, a + 1000, [](int x, int y) { return x > y; });
    for (int i = 0; i < 1000; ++i) {
        EXPECT_EQ(a[i], 999 - i);
    }
}

TEST(QuickSortTest, Subrange) {
    int a[] = { 99, 5, 2, 1, 88 };
    ::sort(a + 1, a + 4, Less);
    EXPECT_EQ(a[0], 99);
    EXPECT_EQ(a[1], 1);
    EXPECT_EQ(a[2], 2);
    EXPECT_EQ(a[3], 5);
    EXPECT_EQ(a[4], 88);
}

TEST(QuickSortTest, Strings) {
    std::string a[1200];
    for (int i = 0; i < 1200; ++i) {
        a[i] = std::string(80, 'a' + i % 20) + std::to_string(i);
    }
    std::string expected[1200];
    std::copy(a, a + 1200, expected);
    std::sort(expected, expected + 1200);
    ::sort(a, a + 1200,
        [](const std::string& x, const std::string& y) { return x < y; });
    EXPECT_TRUE(std::equal(a, a + 1200, expected));
}

TEST(QuickSortTest, LargeRandomArray) {
    std::mt19937 generator(42);
    std::uniform_int_distribution<int> distribution(-10000, 10000);
    std::vector<int> a(100000);
    for (int& value : a) {
        value = distribution(generator);
    }
    CheckInts(a.data(), a.data() + a.size());
}

TEST(QuickSortTest, PureAlgorithms) {
    int a[] = { 4, 2, 7, 0, -1, 5, 3 };
    int b[] = { 4, 2, 7, 0, -1, 5, 3 };
    quick_sort::QuickSort(a, a + 7, Less, 1);
    quick_sort::InsertionSort(b, b + 7, Less);
    int expected[] = { -1, 0, 2, 3, 4, 5, 7 };
    EXPECT_TRUE(std::equal(a, a + 7, expected));
    EXPECT_TRUE(std::equal(b, b + 7, expected));
}
