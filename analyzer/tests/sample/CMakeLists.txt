
target_compile_definitions(${CXXA_TEST_MODULE}
        PRIVATE
        CXXAT_SAMPLE_SOURCE="${CMAKE_CURRENT_SOURCE_DIR}/test_src.cpp"
)

target_sources(${CXXA_TEST_MODULE}
        PRIVATE
        test.cpp
)
