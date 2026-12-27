#pragma once
#include <stdbool.h>
#include <stdint.h>

struct Buttons
{
    bool a;
    bool b;
    bool x;
    bool y;
    bool start;
    bool home;
    bool select;
    bool left_bumper;
    bool right_bumper;
    bool left_stick_press;
    bool right_stick_press;
    bool dpad_up;
    bool dpad_down;
    bool dpad_left;
    bool dpad_right;
};

struct AnalogStick
{
    int16_t x; // positive right
    int16_t y; // positive up
};

struct GamepadState
{
    struct Buttons buttons;
    struct AnalogStick left_analog;
    struct AnalogStick right_analog;
    uint8_t left_trigger;
    uint8_t right_trigger;
};
