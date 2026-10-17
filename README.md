# Fall Detection Simulation

A wheelchair tip-over and obstacle warning system built on Arduino. It has two parts:

- An **MPU6050 accelerometer** reads the chair's tilt. As the tilt gets worse, the buzzer beeps faster and higher, and the red LED flashes when a fall is detected.
- An **ultrasonic sensor** measures the distance to obstacles, shows it on a 4-digit 7-segment display, and sounds a proximity alarm.

A **Processing** sketch reads the pitch and roll that the Arduino sends over serial, and draws a 3D wheelchair that tilts along with the real device.

## Repository contents

| File | Board | Purpose |
|---|---|---|
| `Fall_Proximity_Detection.ino` | Arduino Mega | Main firmware. The active code (bottom section) combines tilt detection, proximity detection and the display. Two earlier stand-alone versions (proximity only, 45° fall only) are kept above it, commented out. |
| `Fall_Proximity_Detection.pde` | PC (Processing 3/4) | 3D wheelchair visualiser driven by the serial pitch/roll stream. |
| `uno_stepper.ino` | Arduino Uno | Experiment that turns a stepper motor when the X-axis tilt is 20–50°, for example to test a corrective actuator. |
| `images/` | — | Renders of the simulation (see below). |

## Hardware and wiring (`Fall_Proximity_Detection.ino`)

| Component | Pins |
|---|---|
| HC-SR04 ultrasonic | TRIG 9, ECHO 10 |
| MPU6050 (I²C) | SDA 20, SCL 21 on the Mega |
| Buzzer | 43 |
| Red LED | 42 |
| 4-digit 7-seg (common cathode) | segments a–g, dp → 34, 13, 8, 12, 35, 11, 36, 37; digits D1–D4 → 38, 39, 40, 41 |

Pins 34–43 exist only on a Mega, so the main sketch needs a Mega 2560. Install the **MPU6050** library (by Electronic Cats / i2cdevlib) from the Arduino Library Manager.

`uno_stepper.ino` drives a 4-wire stepper through a driver board (e.g. ULN2003) on pins 8–11. It uses the same MPU6050 connected to A4/A5.

## How it works

Each pass through `loop()`:

1. **Proximity check.** The firmware reads the distance from the HC-SR04 (`duration / 2 / 29.1` gives cm) and sets the beep pattern:

   | Distance | Buzzer |
   |---|---|
   | < 20 cm | 1000 Hz, 50 ms on / 50 ms off |
   | < 50 cm | 800 Hz, 200 / 200 ms |
   | < 100 cm | 600 Hz, 500 / 500 ms |
   | ≥ 100 cm | off |

2. **Telemetry.** Once per second it sends `pitch,roll` over serial at 9600 baud, where `pitch = atan2(ay, az)` and `roll = atan2(ax, az)`, both in degrees.
3. **Tilt check (`checkTilt`).** This uses only the absolute pitch:

   | \|pitch\| | Response |
   |---|---|
   | > 45° | **Fall alert**: 5 rapid 1200 Hz beeps and the red LED flashes |
   | > 30° | 800 Hz medium beeps |
   | > 20° | 600 Hz slow beeps |
   | ≤ 20° | buzzer off |

4. **Display refresh.** The 7-segment display is multiplexed, one digit every 2 ms. Every buzzer wait loop calls `refreshDisplay()` so the display stays lit while the buzzer is sounding.

## Running the visualiser

1. Upload `Fall_Proximity_Detection.ino` to the Mega.
2. Open `Fall_Proximity_Detection.pde` in Processing.
3. Change `portName` to your board's port (it is hard-coded as `/dev/tty.usbmodem12101`). Uncomment `print(Serial.list())` to list the available ports.
4. Close the Arduino Serial Monitor, because only one program can hold the port, then run the sketch.

The visualiser applies `rotateZ(-pitch)` and then `rotateX(roll)` to the model: grey seat, red backrest, small front castors and large rear wheels.

Isometric view of the model, with lighting and magnification added for clarity (the sketch itself draws flat, unlit shapes). The wheels appear as open rings because `cylinder()` draws only the side surface, with no end caps:

![Isometric view of the wheelchair model](images/isometric.png)

## Simulated output

These frames were rendered from the visualiser's geometry and rotation code for fixed pitch and roll values. The coloured badge in the top-left corner was added for this documentation and is **not** part of the Processing sketch. It shows the alert tier that `checkTilt()` would choose for that pitch.

| Stable (0°) | Caution (25°) |
|---|---|
| ![Stable](images/tilt_stable.png) | ![Caution](images/tilt_caution.png) |
| **Warning (38°)** | **Fall alert (60°)** |
| ![Warning](images/tilt_warning.png) | ![Fall](images/tilt_fall.png) |

**Sideways roll (pitch 10°, roll 35°):** this frame shows a known limitation. `checkTilt()` checks only pitch, so a large sideways roll does **not** trigger an alert.

![Roll](images/tilt_roll.png)

## Known limitations / ideas

- Tilt alerts ignore roll. A check like `max(|pitch|, |roll|)` would also catch sideways tip-overs.
- The buzzer routines block. A fall alert takes about 700 ms, during which the proximity sensor is not read.
- Both `pulseIn` calls have no timeout, so with no echo `loop()` can stall for up to 1 s.
- In `uno_stepper.ino` both tilt ranges step the motor forward. The "backward" branch would need a negative step count.
