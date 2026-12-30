#include "bfs.h"

#include <gtest/gtest.h>

namespace {
constexpr int kWidth = 4097;
constexpr int kSink = kWidth + 1;

void check(int count, int source, const auto& neighbors, const std::vector<int>& expected) {
  EXPECT_EQ(bfs::sequential_bfs(count, source, neighbors), expected);
  const auto actual = bfs::parallel_bfs(count, source, neighbors);
  for (int v = 0; v < count; ++v) {
    ASSERT_EQ(actual[v], expected[v]) << "vertex " << v;
  }
}

TEST(Bfs, DirectedCyclesDuplicatesAndUnreachableVertices) {
  const std::vector<std::vector<int>> edges{{1}, {2}, {2, 0, 0, 3}, {1, 4}, {}, {2}};
  check(edges.size(), 2, [&](int v, auto visit) {
    for (int u : edges[v]) visit(u);
  }, {1, 2, 0, 1, 2, -1});
}

TEST(Bfs, CompetingDiscoveriesAcrossBlocks) {
  std::vector<int> expected(kSink + 2, 1);
  expected[0] = 0;
  expected[kSink] = 2;
  expected[kSink + 1] = 3;
  std::atomic<int> expansions{0};
  check(expected.size(), 0, [&](int v, auto visit) {
    if (v == 0) {
      for (int u = 1; u <= kWidth; ++u) visit(u);
    } else if (v < kSink) {
      visit(kSink);
    } else if (v == kSink) {
      ++expansions;
      visit(kSink + 1);
    }
  }, expected);
  EXPECT_EQ(expansions.load(), 2); // Once per traversal.
}
} // namespace
