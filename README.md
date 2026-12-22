# N0M — Not an Ordinary Mouse

A DIY Bluetooth joystick mouse built around an ESP32 and a 2-axis joystick module.

## Features

- Bluetooth mouse cursor control.
- Short joystick-button press: left click.
- Hold the joystick button for at least 350 ms, without moving the stick: right click.
- Hold the button and move the joystick on the scrolling axis: scroll.

## Hardware

- ESP32 classic development board (Arduino IDE: ESP32 Dev Module)
- 2-axis analog joystick module

### Wiring

| Joystick module | ESP32 |
|---|---|
| VRX | GPIO 34 |
| VRY | GPIO 35 |
| SW | GPIO 27 |
| VCC | 3.3V |
| GND | GND |

## Arduino setup

1. Install ESP32 board support in Arduino IDE.
2. Install the `HijelHID_BLEMouse` library and any dependencies it requires.
3. Open `src/N0M.ino`.
4. Select **ESP32 Dev Module** and the correct serial port.
5. Keep the joystick centred while the board starts; the sketch calibrates its neutral position.
6. Upload the sketch and pair the Bluetooth device named **N0M** with your computer.

## Controls

| Action | Result |
|---|---|
| Move joystick | Move cursor |
| Brief button press and release | Left click |
| Hold button for 350 ms or longer, then release | Right click |
| Hold button and move joystick on the scroll axis | Scroll |

The current sketch maps cursor movement as `mouseX = -yMove` and `mouseY = xMove`. If your joystick is mounted differently, adjust the signs in the sketch.

## Configuration

Tune these values near the top of `src/N0M.ino`:

- `DEADZONE`: ignores small joystick drift.
- `SENSITIVITY`: controls cursor movement speed.
- `MAX_SPEED`: caps movement per loop.
- `RIGHT_HOLD_TIME`: right-click hold threshold in milliseconds.
- `SCROLL_GAIN`: scroll sensitivity.

## Notes

- The sketch is preserved as supplied for this project; it has not been independently compiled or hardware-tested here.
- Check the installed `HijelHID_BLEMouse` library version for compatibility.
- This project uses Bluetooth HID on the classic ESP32; it is not a native USB-HID mouse.

## Name

**N0M** stands for **Not an Ordinary Mouse**.
