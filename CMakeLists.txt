cmake_minimum_required(VERSION 3.20.0)

project("XCB Cairo Tester")

find_package(PkgConfig REQUIRED)
pkg_check_modules(CAIRO REQUIRED cairo)
pkg_check_modules(XCB REQUIRED xcb)
pkg_check_modules(XCB_UTIL REQUIRED xcb-util)

add_executable(main src/main.cpp)

target_include_directories(main
    PRIVATE
        ${XCB_INCLUDE_DIRECTORIES}
        ${XCB_UTIL_INCLUDE_DIRECTORIES}
        ${CAIRO_INCLUDE_DIRECTORIES}
)

target_link_libraries(main
    PRIVATE
        ${XCB_LIBRARIES}
        ${XCB_UTIL_LIBRARIES}
        ${CAIRO_LIBRARIES}
)