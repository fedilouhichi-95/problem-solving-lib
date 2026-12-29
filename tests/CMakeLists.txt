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
    test_io.cpp
    test_master.cpp
    test_property.cpp
    test_lca.cpp
    test_shortest_paths.cpp
    test_flow.cpp
    test_suffix_array.cpp
    test_suffix_automaton.cpp
    test_geometry.cpp
)

target_link_libraries(psl_tests PRIVATE psl::psl Catch2::Catch2WithMain)
psl_enable_warnings(psl_tests)

if(PSL_TEST_NO_INT128)
    target_compile_definitions(psl_tests PRIVATE PSL_NO_INT128)
endif()

include(Catch)
catch_discover_tests(psl_tests)
