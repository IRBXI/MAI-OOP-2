project(ArrayTests)

add_executable(array_unit ../test_main.cpp unit.cpp)
target_link_libraries(array_unit array gtest_main)
