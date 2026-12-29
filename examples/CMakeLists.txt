set(PSL_EXAMPLES
    quickstart
    data_structures
    graph_algorithms
    math_and_strings
)

foreach(example_name IN LISTS PSL_EXAMPLES)
    add_executable(psl_example_${example_name} ${example_name}.cpp)
    target_link_libraries(psl_example_${example_name} PRIVATE psl::psl)
    psl_enable_warnings(psl_example_${example_name})
endforeach()
