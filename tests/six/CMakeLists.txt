project(SixTests)

add_executable(six_unit ../test_main.cpp unit.cpp)
target_link_libraries(six_unit six gtest_main)
