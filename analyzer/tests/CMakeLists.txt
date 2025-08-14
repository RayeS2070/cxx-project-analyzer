project(cxx-analyzer-gtests LANGUAGES CXX C)

find_package(GTest CONFIG REQUIRED)

set(CXXA_TEST_MODULE cxx-analyzer-tests)

add_executable(${CXXA_TEST_MODULE})

target_sources(${CXXA_TEST_MODULE}
        PRIVATE
        main.cpp
)

add_subdirectory(sample)

target_link_libraries(${CXXA_TEST_MODULE} PRIVATE GTest::gtest GTest::gmock)

target_link_libraries(${CXXA_TEST_MODULE} PRIVATE cxx-analazer)

add_test(CXXA-TEST ctests COMMAND ${CXXA_TEST_MODULE})
