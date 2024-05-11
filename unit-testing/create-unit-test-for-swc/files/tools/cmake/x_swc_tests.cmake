set(
    port_swc_tests_sources_list
    # Main test files
    ${port_swc}/tests/unit/test_x_swc.c
    # Any mocked file will be under ${MOCK_FILE_PATH}/mocks/mock_headerFileName.c
    ${MOCK_FILE_PATH}/mocks/mock_Det.c
    # Include Test Runners 
    ${x_swc}/tests/unit/test_runners/test_runner.c
    ${x_swc}/tests/unit/test_runners/test_main.c

)

set(
    port_swc_ut_sources_list

)

set (
    port_swc_mock_header_files
    )

set(
    port_swc_tests_includes

)

set(
    port_swc_tests_compile_options
)

set(
    port_swc_tests_defines
)
