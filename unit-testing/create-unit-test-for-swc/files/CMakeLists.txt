# CMake Version Check
cmake_minimum_required(VERSION 3.14)

# Project
project(x_swc 
        LANGUAGES C CXX
        VERSION "1.0.0"
        DESCRIPTION "x_swc")

##############################################################################
# Extract Module Path in build/CMake/Test/                                   #
##############################################################################
extract_module_path(x_swc MOCK_FILE_PATH)

##############################################################################
# Include Common Compilation Settings                                       #
##############################################################################
include(tools/cmake/x_swc_compile.cmake)

##############################################################################
# Build Configuration                                                        #
##############################################################################

# Compilation Mode: Only build the library

if(MODE STREQUAL "COMPILING")
  add_library(x_swc ${x_swc_sources_list})
  target_compile_options(x_swc PRIVATE ${x_swc_compile_options})
  target_include_directories(x_swc PRIVATE ${x_swc_includes})
  target_compile_definitions(x_swc PRIVATE ${x_swc_defines})
elseif (MODE STREQUAL "TESTING")
  include(tools/cmake/x_swc_tests.cmake)
  add_library(x_swc ${x_swc_ut_sources_list})
  target_compile_options(x_swc PRIVATE ${x_swc_tests_compile_options})
  target_include_directories(x_swc PRIVATE ${x_swc_tests_includes})
  target_compile_definitions(x_swc PRIVATE ${x_swc_tests_defines})
endif()

if(MODE STREQUAL "TESTING")  
  # Execute CMock script
  execute_process(
    COMMAND ruby ${CMOCK_SCRIPT} -o${CMOCK_CONFIG_FILE} ${x_swc_mock_header_files}
    OUTPUT_VARIABLE CMOCK_OUTPUT
    WORKING_DIRECTORY ${MOCK_FILE_PATH}  #  /workspace/tools/build/CMake/Test/software/bsw/mcal/x_swc
  )
  message("CMock output: ${CMOCK_OUTPUT}")

  # Testing Mode: Build the library and test executable
  add_executable(x_swc_test ${x_swc_tests_sources_list} ${unity_common_sources})
  target_compile_definitions(x_swc_test PRIVATE ${x_swc_tests_defines})
  target_compile_options(x_swc_test PRIVATE ${x_swc_tests_compile_options})
  target_include_directories(x_swc_test PRIVATE ${x_swc_tests_includes} ${unity_common_includes})
  target_link_libraries(x_swc_test PRIVATE ${x_swc_tests_libs})
endif()
