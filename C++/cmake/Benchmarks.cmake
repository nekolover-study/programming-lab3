find_package(benchmark CONFIG REQUIRED)
add_executable(lr3_benchmarks benchmarks/main.cpp)
target_link_libraries(lr3_benchmarks PRIVATE adt benchmark::benchmark_main)
