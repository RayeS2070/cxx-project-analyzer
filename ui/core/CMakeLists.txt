cmake_minimum_required(VERSION 4.0.3)
project(cxx-ui-core LANGUAGES CXX C)

find_package(EnTT CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)

set(AA_ENABLE_TESTING OFF)
add_subdirectory(third_party/AnyAny)

set(CXXA_MODULE cxxa-ui-core)

add_library(${CXXA_MODULE} OBJECT)

add_subdirectory(src)

target_include_directories(${CXXA_MODULE} INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_include_directories(${CXXA_MODULE} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(${CXXA_MODULE}
        PUBLIC
        anyanylib
        glm
        Boost::stacktrace_backtrace
        boost_stacktrace_from_exception
        dl
        fmt::fmt
        spdlog::spdlog
        magic_enum::magic_enum
)

target_link_libraries(${CXXA_MODULE}
        PRIVATE
        ctre::ctre
)

# target_compile_options(${CXXA_MODULE}
#         PUBLIC
#         -fsanitize=address,undefined
#         -static-libsan
#         -fno-omit-frame-pointer
# )

# target_link_options(${CXXA_MODULE}
#         PUBLIC
#         -static-libsan
#         -fsanitize=address,undefined
# )
