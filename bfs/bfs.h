#pragma once

#include <parlay/parallel.h>

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <memory>
#include <utility>
#include <vector>

namespace bfs {
namespace detail {
constexpr std::size_t kBlockSize = 96;

inline void initialize(int* begin, int* end) {
  if (end - begin <= 262144) {
    std::fill(begin, end, -1);
    return;
  }
  int* mid = begin + (end - begin) / 2;
  parlay::par_do([&] { initialize(begin, mid); }, [&] { initialize(mid, end); });
}
} // namespace detail

template <class Neighbors>
std::vector<int> sequential_bfs(int count, int source, const Neighbors& neighbors) {
  std::vector<int> distance(count, -1);
  distance[source] = 0;
  std::vector<int> frontier{source}, next;
  while (!frontier.empty()) {
    next.clear();
    for (int v : frontier) {
      neighbors(v, [&](int u) {
        if (distance[u] == -1) {
          distance[u] = distance[v] + 1;
          next.push_back(u);
        }
      });
    }
    frontier.swap(next);
  }
  return distance;
}

template <class Neighbors>
std::unique_ptr<int[]> parallel_bfs(int count, int source, const Neighbors& neighbors) {
  auto distance = std::make_unique_for_overwrite<int[]>(count);
  detail::initialize(distance.get(), distance.get() + count);
  distance[source] = 0;
  std::vector<int> frontier{source};
  std::vector<std::vector<int>> blocks;
  std::vector<std::size_t> offsets;

  for (int level = 0; !frontier.empty(); ++level) {
    const auto n = (frontier.size() + detail::kBlockSize - 1) / detail::kBlockSize;
    if (blocks.size() < n) {
      blocks.resize(n);
      offsets.resize(n + 1);
    }
    const auto expand = [&](const auto& self, std::size_t first, std::size_t last) -> void {
      if (last - first > 1) {
        const auto mid = first + (last - first) / 2;
        parlay::par_do([&] { self(self, first, mid); },
                       [&] { self(self, mid, last); });
        return;
      }
      const auto b = first;
      int* const dist = distance.get();
      const int* const input = frontier.data();
      const int next_level = level + 1;
      auto output = std::move(blocks[b]);
      output.clear();
      const auto end = std::min(frontier.size(), (b + 1) * detail::kBlockSize);
      for (auto i = b * detail::kBlockSize; i < end; ++i) {
        const int v = input[i];
        neighbors(v, [&](int u) {
          std::atomic_ref<int> d(dist[u]);
          int unseen = -1;
          if (d.load(std::memory_order_relaxed) == unseen &&
              d.compare_exchange_strong(unseen, next_level, std::memory_order_relaxed)) {
            output.push_back(u);
          }
        });
      }
      offsets[b + 1] = output.size();
      blocks[b] = std::move(output);
    };
    expand(expand, 0, n);

    offsets[0] = 0;
    for (std::size_t b = 0; b < n; ++b) {
      offsets[b + 1] += offsets[b];
    }
    frontier.resize(offsets[n]);
    const auto compact = [&](const auto& self, std::size_t first, std::size_t last) -> void {
      if (last - first > 64) {
        const auto mid = first + (last - first) / 2;
        parlay::par_do([&] { self(self, first, mid); },
                       [&] { self(self, mid, last); });
        return;
      }
      for (auto b = first; b < last; ++b) {
        std::copy(blocks[b].begin(), blocks[b].end(), frontier.begin() + offsets[b]);
      }
    };
    compact(compact, 0, n);
  }
  return distance;
}
} // namespace bfs
