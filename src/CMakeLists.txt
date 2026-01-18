add_library(sensor_ltr390 STATIC
    ${CMAKE_CURRENT_LIST_DIR}/ltr390.c
)

target_include_directories(sensor_ltr390
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
)

target_link_libraries(sensor_ltr390 PUBLIC
    pico_stdlib
    hardware_i2c
)

target_compile_options(sensor_ltr390 PRIVATE
    -Wall
    -Wextra
    -Wshadow
    -Wconversion
)
