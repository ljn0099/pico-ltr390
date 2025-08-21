add_executable(ltr390_test
    ltr390Test.c
)

target_link_libraries(ltr390_test
    pico_stdlib
    hardware_i2c
    sensor_ltr390
    Unity
)

add_test(ltr390_test ltr390_test)

pico_enable_stdio_usb(ltr390_test 0)
pico_enable_stdio_uart(ltr390_test 1)

pico_add_extra_outputs(ltr390_test)
