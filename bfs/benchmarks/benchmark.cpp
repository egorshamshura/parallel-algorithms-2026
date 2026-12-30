#include "bfs.h"

#include <chrono>
#include <iostream>

namespace {
constexpr int kSide = 500;
constexpr int kPlane = kSide * kSide;
constexpr int kCount = kPlane * kSide;
constexpr int kRuns = 3;

void neighbors(int v, auto visit) {
  const int x = v % kSide, y = v / kSide % kSide, z = v / kPlane;
  if (x > 0) visit(v - 1);
  if (x + 1 < kSide) visit(v + 1);
  if (y > 0) visit(v - kSide);
  if (y + 1 < kSide) visit(v + kSide);
  if (z > 0) visit(v - kPlane);
  if (z + 1 < kSide) visit(v + kPlane);
}

double measure(auto traverse) {
  const auto start = std::chrono::steady_clock::now();
  auto distance = traverse();
  const std::chrono::duration<double> elapsed = std::chrono::steady_clock::now() - start;
  for (int v = 0; v < kCount; ++v) {
    if (distance[v] != v % kSide + v / kSide % kSide + v / kPlane) {
      throw std::runtime_error("Incorrect grid distance");
    }
  }
  return elapsed.count();
}
} // namespace

int main() {
  const auto grid = [](int v, auto visit) { neighbors(v, visit); };
  double sequential = 0, parallel = 0;
  std::cout << "500x500x500\n";
  for (int i = 0; i < kRuns; ++i) {
    sequential += measure([&] { return bfs::sequential_bfs(kCount, 0, grid); });
    parallel += measure([&] { return bfs::parallel_bfs(kCount, 0, grid); });
  }
  std::cout << "Sequential mean: " << sequential / kRuns << " s\n"
            << "Parallel mean: " << parallel / kRuns << " s\n"
            << "Speedup: " << sequential / parallel << "x\n";
}
