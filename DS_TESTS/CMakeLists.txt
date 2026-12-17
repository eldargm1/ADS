create_executable_project(DS_TESTS)
target_include_directories(DS_TESTS PUBLIC ${CMAKE_SOURCE_DIR})
target_link_libraries(DS_TESTS gtest gtest_main)
add_test(NAME DS_TESTS COMMAND DS_TESTS)
