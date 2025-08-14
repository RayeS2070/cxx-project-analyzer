cmake_minimum_required(VERSION 4.0.3)
project(cxx-project-analyzer-ui LANGUAGES CXX C)

add_subdirectory(core)

set(CXXA_MODULE cxxa-ui)

find_package(Vulkan REQUIRED)
find_package(imgui CONFIG REQUIRED)

add_executable(${CXXA_MODULE})

target_sources(${CXXA_MODULE}
        PRIVATE
        src/main.cpp
        src/application.cpp
)

add_subdirectory(src/widgets)

target_link_libraries(${CXXA_MODULE}
        PRIVATE
        cxxa-ui-core
        ${glfw3_LIBRARIES}
        Vulkan::Vulkan
        imgui::imgui
)

target_link_libraries(${CXXA_MODULE}
        PUBLIC
        Boost::stacktrace_backtrace
        boost_stacktrace_from_exception
        dl
)

target_link_libraries(${CXXA_MODULE} PUBLIC
        fmt::fmt
        spdlog::spdlog
)

target_link_libraries(${CXXA_MODULE}
        PUBLIC
        magic_enum::magic_enum
)
