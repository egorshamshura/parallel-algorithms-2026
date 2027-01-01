add_library(Bfs_lib INTERFACE)
target_include_directories(Bfs_lib INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(Bfs_lib INTERFACE parlay)

find_package(GTest CONFIG REQUIRED)

add_executable(Bfs_test tests/correctness_test.cpp)
target_link_libraries(Bfs_test PRIVATE Bfs_lib GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(Bfs_test)

add_subdirectory(benchmarks)
