cmake_minimum_required(VERSION 3.14)
project(psl VERSION 0.2.0 LANGUAGES CXX DESCRIPTION "Header-only C++17 Problem Solving Library")

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

add_library(psl INTERFACE)
add_library(psl::psl ALIAS psl)

target_include_directories(psl
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_compile_features(psl
    INTERFACE
        cxx_std_17
)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(PSL_IS_TOP_LEVEL ON)
else()
    set(PSL_IS_TOP_LEVEL OFF)
endif()

option(BUILD_TESTS "Build psl test suite" ${PSL_IS_TOP_LEVEL})
option(BUILD_EXAMPLES "Build psl code examples" OFF)
option(BUILD_BENCHMARKS "Build psl benchmarks" OFF)
option(PSL_TEST_NO_INT128 "Force portable mul_mod fallback in tests" OFF)

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/CompilerWarnings.cmake)

install(TARGETS psl EXPORT pslTargets)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT pslTargets
    FILE pslTargets.cmake
    NAMESPACE psl::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/psl
)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/pslConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/pslConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/psl
)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/pslConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)
install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/pslConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/pslConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/psl
)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/cmake/psl.pc.in ${CMAKE_CURRENT_BINARY_DIR}/psl.pc @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/psl.pc DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

if(BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()
