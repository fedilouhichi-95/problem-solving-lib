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
)

target_link_libraries(psl_tests PRIVATE psl::psl Catch2::Catch2WithMain)

if(MSVC)
    target_compile_options(psl_tests PRIVATE /W4 /WX)
else()
    target_compile_options(psl_tests PRIVATE -Wall -Wextra -Werror)
endif()

include(Catch)
catch_discover_tests(psl_tests)

option(PSL_TEST_NO_INT128 "Force portable mul_mod fallback in tests" OFF)
if(PSL_TEST_NO_INT128)
    target_compile_definitions(psl_tests PRIVATE PSL_NO_INT128)
endif()
