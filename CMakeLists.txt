cmake_minimum_required(VERSION 3.13)

set(PICO_BOARD pico2_w)
include(pico_sdk_import.cmake)          # must come before project()

project(nimbus_plus C CXX ASM)
set(CMAKE_C_STANDARD 11)
pico_sdk_init()

add_executable(nimbus_plus
    main.c
    bt_hid_host.c
    nimbus_decoder.c
    xinput_encoder.c
    usb_descriptors.c
    xinput_driver.c
    report_mailbox.c
)

target_include_directories(nimbus_plus PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}           # so BTstack finds btstack_config.h
)


target_link_libraries(nimbus_plus PRIVATE
    pico_stdlib
    pico_cyw43_arch_none                # CYW43 driver, no Wi-Fi/lwIP
    pico_btstack_cyw43                  # BTstack <-> CYW43
    pico_btstack_classic                # Classic: L2CAP, SDP, HID host
    tinyusb_device                      # TinyUSB for Xinput
)

target_compile_definitions(nimbus_plus PRIVATE
    REMOTE_ADDR_STRING=\"28:9A:4B:52:01:29\"
    # WANT_HCI_DUMP=1                    # uncomment when debugging Bluetooth
)

pico_enable_stdio_uart(nimbus_plus 1)   # logs via the probe's UART
pico_enable_stdio_usb(nimbus_plus 0)    # USB will be the XInput gamepad later
pico_add_extra_outputs(nimbus_plus)     # .uf2/.hex/.bin besides .elf