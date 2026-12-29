add_executable(psl_bench bench_main.cpp)
target_link_libraries(psl_bench PRIVATE psl::psl)
psl_enable_warnings(psl_bench)
