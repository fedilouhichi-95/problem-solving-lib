include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.5.2
)

FetchContent_MakeAvailable(Catch2)

add_executable(psl_tests
    test_union_find.cpp
    test_segment_tree.cpp
    test_fenwick_tree.cpp
    test_sparse_table.cpp
    test_graph.cpp
    test_mst.cpp
    test_math.cpp
    test_string.cpp
)

target_link_libraries(psl_tests PRIVATE psl::psl Catch2::Catch2WithMain)

include(Catch)
catch_discover_tests(psl_tests)
