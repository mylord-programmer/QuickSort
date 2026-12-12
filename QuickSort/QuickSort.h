#ifndef QUICKSORT_H_
#define QUICKSORT_H_

#include <utility>

namespace quick_sort {

// Порог по пробному замеру (GCC, -O2). 
inline constexpr int kInsertionThreshold = 256;

// Собственный обмен: три перемещения, без std::swap.
template <typename T>
void Exchange(T& a, T& b) {
  if (&a == &b) {
    return;
  }
  T temp(std::move(a));
  a = std::move(b);
  b = std::move(temp);
}

// last не входит в сортируемый диапазон [first, last).
template <typename T, typename Compare>
void InsertionSort(T* first, T* last, Compare comp) {
  if (first == last) {
    return;
  }
  for (T* i = first + 1; i < last; ++i) {
    T value(std::move(*i));
    T* j = i;
    // Сдвигаем большие элементы вправо, пока не найдем место для value.
    while (j > first && comp(value, *(j - 1))) {
      *j = std::move(*(j - 1));
      --j;
    }
    *j = std::move(value);
  }
}

template <typename T, typename Compare>
T* Partition(T* first, T* last, Compare comp) {
  T* middle = first + (last - first) / 2;
  T* pivot = last - 1;

  // Упорядочиваем три элемента, после чего медиана находится в middle.
  if (comp(*middle, *first)) {
    Exchange(*middle, *first);
  }
  if (comp(*pivot, *first)) {
    Exchange(*pivot, *first);
  }
  if (comp(*pivot, *middle)) {
    Exchange(*pivot, *middle);
  }
  // Опорный элемент лежит в конце и не меняется во время разбиения.
  Exchange(*middle, *pivot);

  T* left = first;
  T* right = pivot;
  // right — правая граница необработанного интервала, не входит в него.
  while (left < right) {
    while (left < right && comp(*left, *pivot)) {
      ++left;
    }
    while (left < right && comp(*pivot, *(right - 1))) {
      --right;
    }
    if (left < right) {
      --right;
      if (left == right) {
        break;
      }
      Exchange(*left, *right);
      ++left;
    }
  }
  // Слева элементы не больше опорного, справа — не меньше (по comp).
  Exchange(*left, *pivot);
  return left;
}

// threshold = 1 отключает сортировку вставками для эксперимента.
template <typename T, typename Compare>
void QuickSort(T* first, T* last, Compare comp, int threshold) {
  while (first != last && last - first > 1) {
    if (last - first <= threshold) {
      InsertionSort(first, last, comp);
      return;
    }
    if (last - first == 2) {
      if (comp(*(first + 1), *first)) {
        Exchange(*first, *(first + 1));
      }
      return;
    }
    T* pivot = Partition(first, last, comp);

    // Меньшую часть сортируем рекурсивно, большую — этим же циклом.
    // Сам опорный элемент уже на своем месте, поэтому исключаем его.
    if (pivot - first < last - (pivot + 1)) {
      QuickSort(first, pivot, comp, threshold);
      first = pivot + 1;
    } else {
      QuickSort(pivot + 1, last, comp, threshold);
      last = pivot;
    }
  }
}

}  // namespace quick_sort

// Публичная функция с сигнатурой из задания.
template <typename T, typename Compare>
void sort(T* first, T* last, Compare comp) {
  quick_sort::QuickSort(first, last, comp, quick_sort::kInsertionThreshold);
}

#endif  // QUICKSORT_H_
