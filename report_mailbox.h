#pragma once
#include <stdint.h>

void mailbox_init(void);
void mailbox_put(const uint8_t* src);
void mailbox_get(uint8_t* const dst);