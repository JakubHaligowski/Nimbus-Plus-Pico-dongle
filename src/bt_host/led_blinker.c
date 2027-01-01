#include "led_blinker.h"

#include "btstack.h"
#include "pico/cyw43_arch.h"

#define BLINK_PERIOD_MS 2000

static btstack_timer_source_t blink_timer;
static bool led_state = false;


void led_blinker_awaiting_connection(void)
{
    btstack_run_loop_remove_timer(&blink_timer);
    btstack_run_loop_set_timer(&blink_timer, BLINK_PERIOD_MS);
    btstack_run_loop_add_timer(&blink_timer);
}

static void timer_callback(btstack_timer_source_t *ts)
{
    UNUSED(ts);
    led_state = !led_state;
    cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, led_state);
    
    btstack_run_loop_set_timer(&blink_timer, BLINK_PERIOD_MS);
    btstack_run_loop_add_timer(&blink_timer);
}

void led_blinker_init(void)
{
    blink_timer.process = &timer_callback;
}

void led_blinker_connected(void)
{
    btstack_run_loop_remove_timer(&blink_timer);
    cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, true);
    led_state = true;
}
