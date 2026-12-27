#include <stdint.h>
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "tusb.h"
#include "report_mailbox.h"
#include "usb_device/xinput_driver.h"
#include "bt_host/bt_hid_host.h"

int main() {
    stdio_init_all();

    if (cyw43_arch_init() != PICO_OK) {
        panic("failed to cyw43");
    }

    mailbox_init();
    btstack_main(0, NULL);
    tusb_init();

    while (1) {
        uint8_t usb_report[20];
        mailbox_get(usb_report);
        send_xinput_report(usb_report);
        tud_task();
    };

    cyw43_arch_deinit();
    return 0;
}
