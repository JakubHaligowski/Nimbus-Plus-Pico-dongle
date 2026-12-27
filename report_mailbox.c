#include "report_mailbox.h"
#include <string.h>
#include "pico/critical_section.h"

#define MAILBOX_SIZE 20

static critical_section_t crit_sec;
static uint8_t usb_report[MAILBOX_SIZE];

void mailbox_init(void)
{
    critical_section_init(&crit_sec);
}

void mailbox_put(const uint8_t* src)
{
    critical_section_enter_blocking(&crit_sec);
    memcpy(usb_report, src, MAILBOX_SIZE);
    critical_section_exit(&crit_sec);
}

void mailbox_get(uint8_t* dst)
{
    critical_section_enter_blocking(&crit_sec);
    memcpy(dst, usb_report, MAILBOX_SIZE);
    critical_section_exit(&crit_sec);
}