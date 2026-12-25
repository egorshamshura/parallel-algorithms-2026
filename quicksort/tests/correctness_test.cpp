#include "quicksort.h"
#include <gtest/gtest.h>
#include <algorithm>
#include <cstdlib>

TEST(QuicksortTest, Correctness) {
  parlay::sequence<int> arr = {5, 2, 9, 1, 5, 6};
  quicksort::quicksort(arr);
  EXPECT_EQ(arr, (parlay::sequence<int>{1, 2, 5, 5, 6, 9}));
}

TEST(RandomizedQuicksortTest, Correctness) {
  parlay::sequence<int> arr;
  for (int i = 0; i < 1000000; ++i) {
    arr.push_back(rand() % 1000);
  }
  parlay::sequence<int> expected = arr;
  std::sort(expected.begin(), expected.end());
  quicksort::quicksort(arr);
  EXPECT_EQ(arr, expected);
}

TEST(QuicksortTest, ReverseSorted) {
  parlay::sequence<int> arr;
  for (int i = 10000000; i > 0; --i) {
    arr.push_back(i);
  }
  parlay::sequence<int> arr_copy = arr;
  auto expected = arr;
  std::sort(expected.begin(), expected.end());

  quicksort::quicksort(arr);
  quicksort::parallel_quicksort(arr_copy);

  EXPECT_EQ(arr, expected);
  EXPECT_EQ(arr_copy, expected);
}

TEST(ParallelQuicksortTest, SortsBothPartitions) {
  parlay::sequence<int> arr;
  for (int i = 0; i < 150000; ++i) {
    arr.push_back((i * 7919) % 10007);
  }
  parlay::sequence<int> expected = arr;
  std::sort(expected.begin(), expected.end());

  parlay::execute_with_scheduler(4, [&] {
    quicksort::parallel_quicksort(arr);
  });

  EXPECT_EQ(arr, expected);
}

TEST(ParallelQuicksortTest, HandlesEdgeCases) {
  const parlay::sequence<int> cases[] = {
      {}, {42}, {1, 2, 3, 4, 5}, {5, 4, 3, 2, 1}, {7, 7, 7, 7}};

  parlay::execute_with_scheduler(4, [&] {
    for (auto arr : cases) {
      auto expected = arr;
      std::sort(expected.begin(), expected.end());
      quicksort::parallel_quicksort(arr);
      EXPECT_EQ(arr, expected);
    }
  });
}
