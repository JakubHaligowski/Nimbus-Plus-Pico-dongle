#pragma once
#include <stdint.h>
#include <stddef.h>
#include "gamepad_state.h"

int encode_xinput_report(uint8_t *report, size_t length, const struct GamepadState *state);