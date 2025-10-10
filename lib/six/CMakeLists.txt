project(Six)

set(SOURCES six.cpp)
set(HEADERS six.hpp)
add_library(six ${SOURCES} ${HEADERS})
target_include_directories(six PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/../array)

target_link_libraries(six PRIVATE array)
