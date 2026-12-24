# EG1311 Obstacle Course Robot

[![Compile sketch](https://github.com/cyxwh/EG1311-Obstacle-Robot/actions/workflows/compile.yml/badge.svg)](https://github.com/cyxwh/EG1311-Obstacle-Robot/actions/workflows/compile.yml)

A 234 g robot that drives over a bump and a ramp, stops in front of a wall, throws a ping pong ball over it and reverses back behind the bump. Built for **EG1311 Design and Make** at NUS (AY2026/27 Semester 1) by Team 3 of section B11. Best graded run: **9 / 10**.

| ![Side view](docs/images/side-right.jpg) | ![CAD render](docs/images/cad-render.png) |
|:-:|:-:|
| Final robot | CAD model |

## Demo

<div align="center">

<a href="docs/media/graded-run.mp4"><img src="docs/media/graded-run.gif" width="480" alt="The robot crossing the bump and ramp, throwing the ball over the wall and reversing back"></a>

*Final graded run ([video](docs/media/graded-run.mp4), no sound)*

</div>

## The task

The course is a starting area, a 3 cm bump, a 10 cm ramp and a wall. The robot has 30 seconds, and nobody may touch it after it leaves the starting area. It must fit in a 30 cm cube at the start, carry exactly one 9 V and six AA batteries, and use only the supplied materials.

| Points | For | Our best run |
|:-:|---|:-:|
| 7 | Clear the bump and ramp, stop within 5 cm of the wall without touching it, carry the ball past the ramp, release it, get it over the wall | 7 |
| 1 | Not the heaviest robot in the section | 1 |
| 1 | The lightest robot in the section | 0 |
| 1 | Return behind the bump afterwards | 1 |

We aimed for the seven base points first, then for low weight.

## Design

| Item | Value |
|---|---|
| Size at start (L × W × H) | 29.5 × 6.8 × 28.0 cm |
| Mass without batteries and ball | 234.1 g |
| Drive | 2 dual-shaft geared DC motors, 4 driven wheels |
| Wheels | 89 mm laser-cut acrylic, 6 spokes, anti-slip strip on the rim |
| Chassis | One 3 mm acrylic strip, about 19 g |
| Electronics | Arduino Uno, L293D motor driver, HC-SR04 ultrasonic sensor, SG90 servo |
| Power | One 9 V battery; the six AA cells are ballast only |

- **Two motors, four driven wheels.** Each motor has a shaft on both sides and turns a pair of wheels. The course is a straight line, so the robot needs no steering.
- **Narrow chassis, wide only where it matters.** The 20 mm strip widens to 45 mm under the batteries and electronics, where the load bends it most.
- **Required weight put to use.** The AA cells must be carried anyway, so they sit low in the middle to keep a tall, narrow robot upright.
- **Cardboard catapult.** A servo on top of a post swings the arm from 5° to 130°. The light arm lets a small servo throw the ball.

| ![Wheel](docs/images/wheel.jpg) | ![Chassis](docs/images/chassis.jpg) | ![Catapult launch](docs/images/catapult-launch.jpg) |
|:-:|:-:|:-:|
| Wheel with anti-slip strip | Chassis | Ball release |

Dimensions, materials and folding steps for every part are in [docs/drawings](docs/drawings/README.md).

## How it works

```mermaid
flowchart TD
    A[Power on, arm at 5°] --> B[Wait 2 s]
    B --> C[Drive forward 3.5 s over bump and ramp<br>sensor ignored]
    C --> D{Wall within 12 cm?}
    D -- no, wait 40 ms --> D
    D -- yes --> E[Brake, wait 0.4 s]
    E --> F[Swing arm to 130° for 1 s, then back]
    F --> G[Reverse until switched off]
```

The sensor is ignored for the first 3.5 seconds of driving, while the robot is crossing the bump and ramp. The [detailed flowchart](docs/images/flowchart.png) covers every step.

## Wiring

![Circuit diagram](docs/images/circuit-tinkercad.png)

| Arduino pin | Connected to |
|---|---|
| 3, 6, 5 | L293D motor A: enable (PWM), direction, direction |
| 11, 9, 10 | L293D motor B: enable (PWM), direction, direction |
| 8 | Servo signal |
| 13, 12 | Ultrasonic trigger, echo |
| Vin | 9 V rail, which also feeds the L293D motor supply |
| 5V | Servo, ultrasonic sensor, L293D logic |

The `Servo` library disables PWM on pins 9 and 10 of an Uno. Those pins only set motor direction here, so the speed control on 3 and 11 is unaffected.

## Build and upload

In the Arduino IDE, open [`src/robot/robot.ino`](src/robot/robot.ino), select **Arduino Uno** and upload. With `arduino-cli`:

```bash
arduino-cli core install arduino:avr
arduino-cli lib install Servo
arduino-cli compile --fqbn arduino:avr:uno src/robot
arduino-cli upload --fqbn arduino:avr:uno -p /dev/cu.usbmodemXXXX src/robot
```

The settings to retune for another robot or course are at the top of the sketch:

| Setting | Value | Meaning |
|---|---|---|
| `SPEED` | 200 | Motor PWM, 0–255 |
| `BLIND_TIME` | 3500 ms | Driving time before the sensor is used |
| `STOP_CM` | 12 cm | Distance at which the robot starts braking |
| `SERVO_HOLD`, `SERVO_FLIP` | 5°, 130° | Arm angles for holding and throwing |

## Problems we solved

| Problem | Cause | Fix |
|---|---|---|
| Wheels and chassis collapsed | Cardboard was too weak for the load | Laser-cut 3 mm acrylic, with material removed only where it carries no load |
| Wheels slipped on the bump | Too little grip | Anti-slip strip around each rim |
| Chassis sagged | The 9 V battery hung midway between the wheels | Moved it next to the rear axle |
| Not enough torque for the bump | Motors ran from the Arduino's 5 V pin and got only about 3 V after the L293D | Fed the L293D directly from the 9 V battery, roughly doubling the motor voltage |
| Ball did not clear the wall | Release was too low and too flat | Taller post, plus a lip on the box that holds the ball for longer |
| Robot stopped too late | It keeps rolling between a sensor reading and a full stop | Tuned `STOP_CM` to 12. At 13, a test run fired on the ramp |

**What we would change:** a fixed stopping distance only works at the speed it was tuned for, and that speed drops as the battery drains. Slowing down in proportion to the remaining distance would need far less retuning.

The full story is in the [project report](docs/report.pdf). Its appendix E is replaced here by [docs/drawings](docs/drawings/README.md).

## Repository layout

```
src/robot/       Arduino sketch used on the final robot
docs/report.pdf  project report
docs/drawings/   dimensioned drawings and folding steps
docs/images/     photos, CAD render, circuit and flowchart
docs/media/      final graded run
```

## Team

EG1311 B11 Team 3: Davian Lye Wei En, Chen Yixin ([@cyxwh](https://github.com/cyxwh)), Alif Danial Bin Aidil Sharil, Ojas Johari, Lim Zhong Han.

## Academic integrity

This repository documents finished coursework. If you are taking EG1311, follow your module's policy on using other people's work.
