#include <string.h>
#include "xinput_encoder.h"
#include "xinput_constants.h"

#define REPORT_TYPE 0x00
#define NM_OF_RESERVED_BYTES 6

static void store_uint16_little_endian(uint8_t *dest, const uint16_t src)
{
    dest[0] = (uint8_t)src;
    dest[1] = (uint8_t)(src >> 8);
}

static uint8_t encode_byte2_buttons(struct Buttons btn) {
    return (uint8_t)btn.right_stick_press << 7
        | (uint8_t)btn.left_stick_press << 6
        | (uint8_t)btn.select << 5
        | (uint8_t)btn.start << 4
        | (uint8_t)btn.dpad_right << 3
        | (uint8_t)btn.dpad_left << 2
        | (uint8_t)btn.dpad_down << 1
        | (uint8_t)btn.dpad_up;
}

static uint8_t encode_byte3_buttons(struct Buttons btn) {
    return (uint8_t)btn.y << 7
        | (uint8_t)btn.x << 6
        | (uint8_t)btn.b << 5
        | (uint8_t)btn.a << 4
        //bit 3 is reserved
        | (uint8_t)btn.home << 2
        | (uint8_t)btn.right_bumper << 1
        | (uint8_t)btn.left_bumper;
}

int encode_xinput_report(uint8_t *report, size_t length, const struct GamepadState *state)
{
    if(!report || !state)
        return -1;

    if(length != XINPUT_REPORT_SIZE)
        return -2;
    
    report[0] = REPORT_TYPE; //byte 0 repot type
    report[1] = XINPUT_REPORT_SIZE; //byte 1 length
    report[2] = encode_byte2_buttons(state->buttons);
    report[3] = encode_byte3_buttons(state->buttons);

    report[4] = state->left_trigger;
    report[5] = state->right_trigger;

    store_uint16_little_endian(&report[6],state->left_analog.x);
    store_uint16_little_endian(&report[8],state->left_analog.y);
    store_uint16_little_endian(&report[10],state->right_analog.x);
    store_uint16_little_endian(&report[12],state->right_analog.y);

    memset(&report[14],0, NM_OF_RESERVED_BYTES);
    
    return 0;
}

