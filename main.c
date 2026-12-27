/**
 * Copyright (c) 2026 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdint.h>
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "btstack.h"
#include "tusb.h"
#include "report_mailbox.h"
#include "xinput_driver.h"


// This is implemented isn pico-sdk/lib/btstack/example/<example name>.c
int btstack_main(int argc, const char * argv[]);

// This is used in some examples to turn the led on and off
// void hal_led_toggle(void){
//     static int led_state;
//     led_state = 1 - led_state;
//     cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, led_state);
// }


int main() {
    stdio_init_all();

    if (cyw43_arch_init() != PICO_OK) {
        panic("failed to cyw43");
    }

    // Setup the example
    mailbox_init();
    btstack_main(0, NULL);
    tusb_init();

    while (1) {
        uint8_t usb_report[20];
        mailbox_get(usb_report);
        send_xinput_report(usb_report);
        tud_task();  // tinyusb device task
    };

    // btstack_run_loop_execute(); // run until btstack_run_loop_trigger_exit is called

    cyw43_arch_deinit();
    return 0;
}
