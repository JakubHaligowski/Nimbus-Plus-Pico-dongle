#include "nimbus_decoder.h"

int decode_nimbus_report(const uint8_t *report, size_t length, struct GamepadState *state)
{
    if(!length || !state)
        return -1;

    if (length != 8)
        return -2;

    // mutiply by 256 does not fill the full range in case of
    // positive value to be fixed
    state->left_analog.x = (int16_t)(int8_t)report[0] * 256;
    state->left_analog.y = (int16_t)(int8_t)report[1] * 256;
    state->right_analog.x = (int16_t)(int8_t)report[2] * 256;
    state->right_analog.y = (int16_t)(int8_t)report[3] * 256;

    state->left_trigger = report[4];
    state->right_trigger = report[5];

    state->buttons.y = report[6] & 1 << 7;
    state->buttons.x = report[6] & 1 << 6;
    state->buttons.b = report[6] & 1 << 5;
    state->buttons.a = report[6] & 1 << 4;
    state->buttons.dpad_left = report[6] & 1 << 3;
    state->buttons.dpad_down = report[6] & 1 << 2;
    state->buttons.dpad_right = report[6] & 1 << 1;
    state->buttons.dpad_up = report[6] & 1;
    // bit 7 is reserved
    state->buttons.start = report[7] & 1 << 6;
    state->buttons.select = report[7] & 1 << 5;
    state->buttons.home = report[7] & 1 << 4;
    state->buttons.right_stick_press = report[7] & 1 << 3;
    state->buttons.left_stick_press = report[7] & 1 << 2;
    state->buttons.right_bumper = report[7] & 1 << 1;
    state->buttons.left_bumper = report[7] & 1;

    return 0;
}
