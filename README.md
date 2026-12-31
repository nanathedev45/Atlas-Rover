# Atlas-Rover

An RC car driven by a **PS4 controller** over Bluetooth, running on an **ESP32**.
Two DC drive motors run through an H-bridge motor driver (L298N-style
`ENA/IN1/IN2`, `ENB/IN3/IN4`), and a servo steers the front wheels.

## Features

- Analog throttle (R2) and brake/reverse (L2) mixed into one signed speed.
- Servo steering from the difference between the right and left stick X axes.
- Steering-straighten override on R1.
- Emergency stop while the PS button is held.
- Motors stop if the controller disconnects.
- Controller LED turns green while connected.
- 5-speed gear shift logic (R1 up, L1 down, rumble at the limits). It is
  implemented but **not yet wired into the main loop**.

## Hardware

| Part                 | Notes |
|----------------------|-------|
| ESP32 dev board      | PlatformIO board `esp32dev` |
| PS4 DualShock 4      | Paired to the ESP32's Bluetooth MAC |
| Dual H-bridge driver | e.g. L298N. Channel A = `ENA, IN1, IN2`, channel B = `ENB, IN3, IN4` |
| 2 × DC motors        | Rear drive, driven in parallel |
| Hobby servo          | Steering, signal on `steerPin`. 90° = straight |

### Pin configuration

Pin numbers live in a git-ignored `.env` file. Copy the template and fill in the
GPIO number for each signal:

```bash
cp .env.example .env
```

`load_env.py` compiles these values into the firmware, so rebuild and reflash
after changing them. The build stops if `.env` or any pin is missing.

## Controls

| Input          | Action |
|----------------|--------|
| R2 (analog)    | Throttle, forward |
| L2 (analog)    | Brake / reverse (`speed = R2 − L2`) |
| Right stick X  | Steer (right stick right → turn right) |
| Left stick X   | Steer (left stick left → turn right; steering = R − L) |
| R1             | Straighten steering to 90°. Gear up when `gearShift()` is enabled |
| L1             | Gear down when `gearShift()` is enabled |
| PS button      | Emergency stop while held |

## Project structure

```
Atlas-Rover/
├── platformio.ini
├── .env.example    # Pin template, copy to .env
├── load_env.py     # Passes .env pins to the build
├── include/        # Pins.h, Motor.h, Steering.h, Controller.h, GearBox.h
└── src/            # main.cpp, Pins.cpp, Motor.cpp, Steering.cpp, Controller.cpp, GearBox.cpp
```

| Module       | Responsibility |
|--------------|----------------|
| `main.cpp`   | `setup()` and `loop()`. Reads the triggers and computes speed |
| `Pins`       | Motor-driver and servo pin globals |
| `Motor`      | `drive()`, `reverse()`, `stop()`, `move()` |
| `Steering`   | Steering servo and `turning()` |
| `Controller` | `rumble()` haptic feedback |
| `GearBox`    | `gearShift()` 1–5 gear state machine |

## Build & flash

Requires [PlatformIO](https://platformio.org/) (CLI or the IDE plugin).

```bash
pio run                  # build
pio run -t upload        # flash the ESP32
pio device monitor -b 115200   # serial log
```

Dependencies are fetched automatically from `platformio.ini`:

- [`aed3/PS4-esp32`](https://github.com/aed3/PS4-esp32)
- [`arduino-libraries/Servo`](https://github.com/arduino-libraries/Servo)

### Pairing the controller

The PS4-esp32 library connects to a controller whose stored "master" MAC address
matches the ESP32. Use a tool such as SixaxisPairTool to set the controller's
master MAC to the ESP32's Bluetooth MAC. If you need a specific address, pass it
to `PS4.begin("xx:xx:xx:xx:xx:xx")`.

## Serial output

The firmware logs at 115200 baud, only when something changes: controller
connected or disconnected, `Drive mode`, `Reverse mode`, `Stationary mode`,
emergency stop, and steering direction. The main loop runs about 50 times per
second (`delay(20)`).
