# parallel-algorithms-2026

## QuickSort

Сборка в релизе:

```
$ cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
$ cmake --build build
$ ./build/quicksort/tests/Quicksort_test
```

Мои результаты 2,3 GHz Quad-Core Intel Core i5:
```
Average Quicksort time: 13.6901 seconds
Average Parallel Quicksort time: 4.08346 seconds
```
bfs:
```
Sequential mean: 5.12946 s
Parallel mean: 1.65559 s
Speedup: 3.09828x
```

