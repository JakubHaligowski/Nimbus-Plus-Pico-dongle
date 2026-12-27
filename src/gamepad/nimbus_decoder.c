#include "nimbus_decoder.h"

static int16_t scale_to_gamepad_state_range(int8_t n)
{
    const int32_t max_int16_val = INT16_MAX;
    const int32_t max_int8_val = INT8_MAX;

    //Nimbus+ descriptor promises [-127 , 127] range
    //for the analog, min INT8 breaks the conversion
    //so we clamp for safety
    if(n==INT8_MIN)
        n=-INT8_MAX;

    return (int16_t)(((int32_t)n) * max_int16_val / max_int8_val);
}


int decode_nimbus_report(const uint8_t *report, size_t length, struct GamepadState *state)
{
    if(!length || !state)
        return -1;

    if (length != 8)
        return -2;

    state->left_analog.x = scale_to_gamepad_state_range(report[0]);
    state->left_analog.y = scale_to_gamepad_state_range(report[1]);
    state->right_analog.x = scale_to_gamepad_state_range(report[2]);
    state->right_analog.y = scale_to_gamepad_state_range(report[3]);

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
    // bit 7 is not used
    state->buttons.start = report[7] & 1 << 6;
    state->buttons.select = report[7] & 1 << 5;
    state->buttons.home = report[7] & 1 << 4;
    state->buttons.right_stick_press = report[7] & 1 << 3;
    state->buttons.left_stick_press = report[7] & 1 << 2;
    state->buttons.right_bumper = report[7] & 1 << 1;
    state->buttons.left_bumper = report[7] & 1;

    return 0;
}
