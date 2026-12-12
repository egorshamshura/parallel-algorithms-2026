#include "quicksort.h"
#include "parlay/parallel.h"
#include "parlay/sequence.h"
#include <algorithm>
#include <random>
#include <utility>

namespace quicksort {
namespace {
constexpr int kParallelCutoff = 1000;

std::mt19937& random_engine() {
  static thread_local std::mt19937 engine(std::random_device{}());
  return engine;
}

std::pair<int, int> partition(parlay::sequence<int>& arr, int left, int right) {
  std::uniform_int_distribution<int> dist(left, right - 1);
  int pivot = arr[dist(random_engine())];
  int i = left;
  int j = right - 1;

  while (i <= j) {
    while (i < right && arr[i] < pivot) {
      i++;
    }
    while (j >= left && arr[j] > pivot) {
      j--;
    }

    if (i <= j) {
      std::swap(arr[i], arr[j]);
      i++;
      j--;
    }
  }

  return {i, j};
}

void quicksort_helper(parlay::sequence<int>& arr, int left, int right) {
  if (right - left > 1) {
    auto [i, j] = partition(arr, left, right);

    if (left < j) {
      quicksort_helper(arr, left, j + 1);
    }
    if (i < right) {
      quicksort_helper(arr, i, right);
    }
  }
}

void parallel_quicksort_helper(parlay::sequence<int>& arr, int left, int right) {
  if (right - left <= kParallelCutoff) {
    quicksort_helper(arr, left, right);
    return;
  }

  auto [i, j] = partition(arr, left, right);

  parlay::par_do([&] {
    parallel_quicksort_helper(arr, left, j + 1);
  }, [&] {
    parallel_quicksort_helper(arr, i, right);
  });
}
} // anonymous namespace

void quicksort(parlay::sequence<int>& arr) {
  quicksort_helper(arr, 0, arr.size());
}

void parallel_quicksort(parlay::sequence<int>& arr) {
  parallel_quicksort_helper(arr, 0, arr.size());
}
} // namespace quicksort
