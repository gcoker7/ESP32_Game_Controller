# ESP32 Bluetooth Game Controller

**Georgia Institute of Technology | ECE 1100 Discovery Project | Fall 2026**

## Project Overview

This project involves the design and development of a Bluetooth game controller using an ESP32 microcontroller. The primary goal was to create a functional controller capable of reliably playing 2D video games, with expanded support for 3D games as a stretch goal.

The controller was developed using off-the-shelf electronic components, breadboards, and custom embedded firmware without requiring a custom PCB.

## Features

- Bluetooth Low Energy (BLE) HID communication
- Two analog joysticks
- Five physical pushbuttons
- Two additional joystick-integrated buttons
- Joystick calibration and dead zones
- ADC sampling and signal averaging
- Simultaneous button and joystick inputs
- PC game compatibility

## Hardware

- ESP32 DevKit V1
- 2 analog joystick modules
- 5 tactile pushbuttons
- Breadboards
- DuPont jumper wires
- USB power cable

## GPIO Configuration

| Component | GPIO |
|---|---|
| Button 1 | 25 |
| Button 2 | 32 |
| Button 3 | 13 |
| Button 4 | 14 |
| Button 5 | 23 |
| Left Joystick X | 34 |
| Left Joystick Y | 35 |
| Left Joystick Switch | 33 |
| Right Joystick X | 36 |
| Right Joystick Y | 39 |
| Right Joystick Switch | 27 |

Both joysticks operate at 3.3V. All buttons utilize the ESP32's internal pull-up resistors.

## Software and Tools

- Arduino IDE
- C/C++
- ESP32-BLE-Gamepad library
- Windows Game Controller Utility
- AntiMicroX
- Git and GitHub

## Engineering Challenges

### Joystick Calibration

Over 5,000 ADC readings were collected to determine the joystick's resting position and characterize electrical noise. A dead zone was implemented to prevent unintended movement, and ADC sample averaging was introduced to improve signal stability.

### Bluetooth Axis Mapping

Initial joystick inputs were incorrectly interpreted by Windows, resulting in an off-center resting position and limited movement. Diagnostic firmware was developed to isolate the Bluetooth communication from the physical hardware. This issue was resolved by implementing a signed axis range of -32767 to 32767.

### Hardware Troubleshooting

Serial Monitor testing was used to isolate faulty connections and identify GPIO input issues independently of Bluetooth communication.

## Testing and Results

The initial controller prototype was successfully tested while playing Super Mario Bros. 3. Following successful gameplay testing, the controller was expanded to include a second analog joystick and additional buttons to support more complex games.

## Skills Developed

- Embedded systems programming
- Analog-to-digital conversion
- Digital and analog circuit interfacing
- Bluetooth HID communication
- Signal filtering and calibration
- Breadboarding and circuit assembly
- Hardware and software debugging
- Electronic system integration
- Technical documentation and version control

## Resources

- [ESP32-BLE-Gamepad Library](https://github.com/lemmingDev/ESP32-BLE-Gamepad)
- [Arduino IDE](https://www.arduino.cc/en/software)
- [AntiMicroX](https://github.com/AntiMicroX/antimicrox)

## Author

Garrett Coker

Electrical Engineering, Georgia Institute of Technology

Fall 2026
