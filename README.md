# Atlas-Rover

An RC car driven by a **PS4 controller** over Bluetooth, running on an **ESP32**.
Two DC drive motors run through an H-bridge motor driver (L298N-style
`ENA/IN1/IN2`, `ENB/IN3/IN4`), and a servo steers the front wheels.

## Features

- Analog throttle (R2) and brake/reverse (L2) mixed into one signed speed.
- Servo steering on the right stick, with a small dead zone.
- Steering-straighten override on R3.
- Emergency stop on the PS button, which stays on until reset.
- Motors stop if the controller disconnects.
- Controller LED turns green while connected.
- 5 gears that limit top speed (R1 up, L1 down, rumble at the limits).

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
| Right stick X  | Steer |
| R3             | Hold to straighten steering to 90° |
| R1 / L1        | Gear up / gear down |
| PS button      | Emergency stop |
| Options        | Reset the emergency stop (triggers released) |

### Gears

The rover starts in gear 1. Gears apply to forward and reverse.

| Gear      | 1   | 2   | 3   | 4   | 5    |
|-----------|-----|-----|-----|-----|------|
| Top speed | 40% | 55% | 70% | 85% | 100% |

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
| `Controller` | `rumble()` and `updateRumble()` haptic feedback |
| `GearBox`    | `gearShift()` and `applyGear()`, gears 1–5 |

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
emergency stop, gear, and steering direction. The main loop runs about 50 times per
second (`delay(20)`).

## License

[MIT](LICENSE)
