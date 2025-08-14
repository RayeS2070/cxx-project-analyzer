cmake_minimum_required(VERSION 4.0.3)
project(cxx-project-analyzer LANGUAGES CXX C)

SET(CMAKE_CXX_STANDARD 20)
SET(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra -pedantic)
add_compile_options(-fno-omit-frame-pointer)
# ?
add_link_options(-Wall -Wextra -pedantic)

find_package(Boost CONFIG REQUIRED COMPONENTS stacktrace_backtrace)
find_package(ctre CONFIG REQUIRED)
find_package(fmt CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(magic_enum CONFIG REQUIRED)

add_subdirectory(ui)
add_subdirectory(analyzer)
