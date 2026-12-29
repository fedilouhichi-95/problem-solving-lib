cmake_minimum_required(VERSION 3.14)
project(psl_consumer LANGUAGES CXX)

find_package(psl 0.2 CONFIG REQUIRED)

add_executable(consumer main.cpp)
target_link_libraries(consumer PRIVATE psl::psl)
