# Nimbus+ Pico dongle

This is firmware for the Raspberry Pi Pico 2 W that lets it act as a USB dongle for the
SteelSeries Nimbus+ gamepad. The Pico connects to a PC and presents itself as an Xbox 360
wired controller. The Pico's Bluetooth module talks to the Nimbus+, and inputs from the
controller are translated on the fly into Xbox controller inputs.

## Building

This is a C project built with CMake on top of the Pico SDK. Before building, you need to
set the `PICO_SDK_PATH` variable to point to the SDK folder. SDK version 2.3.1 is
required; you can get it here: [Pico SDK](https://github.com/raspberrypi/pico-sdk).

Before building, you also need to put the MAC address of your controller in `CMakeLists.txt`
under `REMOTE_ADDR_STRING`. This will be improved in the future.

```bash
#Clone the Pico SDK
git clone -b 2.3.1 https://github.com/raspberrypi/pico-sdk.git
cd pico-sdk && git submodule update --init

#Clone and build the project
git clone https://github.com/JakubHaligowski/Nimbus-Plus-Pico-dongle.git
cd Nimbus-USB-Dongle
export PICO_SDK_PATH=/your/sdk/path
cmake -B build
cmake --build build --parallel $(nproc)
```

## Usage

1. Connect the Pico while holding the BOOTSEL button.
2. Copy `build/nimbus_plus.uf2` to the Pico's USB drive.
3. The Pico reboots and is detected as an XInput controller.
4. Turn on the Nimbus+ by holding the Home button.
5. Press and hold the pairing button until the LEDs on the controller start flashing.
6. The gamepad should connect to the Pico as controller 1.
7. Inputs are forwarded by the Pico to the PC.

## TODO

This is strictly a learning project, so expect bugs, missing features and
spaghetti code. Here is the roadmap.

- [x] Bluetooth connection to the Nimbus+
- [x] XInput over USB (works on Windows and Linux)
- [ ] Refactor the project for better readability
- [x] Fix axis scaling (currently the max is 99.2% in the positive direction)
- [ ] Latency testing and optimization
- [ ] Add host tests for the decoder and the mailbox
- [ ] Answer xpad's "magic message" (removes the -32 warning on Linux)
- [ ] Remove the hardcoded MAC address and remember the last connected controller
- [x] Use the Pico's LED to show state (searching for controller, paired, etc.)
- [ ] Add a DirectInput mode with the ability to switch between modes on the fly
- [ ] Forward the player number to display on the Nimbus+
- [ ] Wake up the PC with the controller

## License

[MIT](https://choosealicense.com/licenses/mit/)
