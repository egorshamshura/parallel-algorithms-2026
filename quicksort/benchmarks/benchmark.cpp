#include "quicksort.h"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <random>
#include <stdexcept>

namespace {
using Sequence = parlay::sequence<int>;
using Seconds = std::chrono::duration<double>;

Seconds measure(void (*sort)(Sequence&), Sequence& input) {
  const auto start = std::chrono::steady_clock::now();
  sort(input);
  return std::chrono::steady_clock::now() - start;
}

void benchmark(const char* label, int size, int runs, auto generate) {
  Seconds sequential{0};
  Seconds parallel{0};
  for (int run = 0; run < runs; ++run) {
    Sequence input(size);
    for (int i = 0; i < size; ++i) {
      input[i] = generate(i);
    }
    auto copy = input;
    auto expected = input;
    std::sort(expected.begin(), expected.end());

    sequential += measure(quicksort::quicksort, input);
    parallel += measure(quicksort::parallel_quicksort, copy);
    if (input != expected || copy != expected) {
      throw std::runtime_error("QuickSort result differs from std::sort");
    }
  }

  std::cout << label << " (" << size << " elements, " << runs << " runs)\n"
            << "Average Quicksort time: " << sequential.count() / runs << " seconds\n"
            << "Average Parallel Quicksort time: " << parallel.count() / runs
            << " seconds" << std::endl;
}
} // namespace

int main() {
  constexpr int reverse_size = 10'000'000;
  benchmark("Reverse sorted", reverse_size, 1, [](int i) { return reverse_size - i; });

  std::mt19937 gen(42);
  benchmark("Random", 100'000'000, 5, [&](int) { return static_cast<int>(gen()); });
}
