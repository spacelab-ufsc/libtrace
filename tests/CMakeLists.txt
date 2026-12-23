find_package(PkgConfig REQUIRED)
pkg_check_modules(CMOCKA REQUIRED IMPORTED_TARGET cmocka)

add_executable(circular_buffer_test
    circular_buffer_test.c
    ../src/circular_buffer.c
)

add_executable(lib_test
    lib_test.c
)

target_link_libraries(circular_buffer_test
    PRIVATE PkgConfig::CMOCKA
)

target_link_libraries(lib_test
    PRIVATE
        libtrace::trace
        PkgConfig::CMOCKA
)

target_include_directories(circular_buffer_test PRIVATE
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/src
)
