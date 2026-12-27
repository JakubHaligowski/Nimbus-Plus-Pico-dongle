#pragma once
#include <stdint.h>
#include <stddef.h>
#include "gamepad_state.h"

int decode_nimbus_report(const uint8_t *report, size_t length, struct GamepadState *state);