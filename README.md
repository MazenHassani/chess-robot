# Chess Robot

A chess-playing robot that uses Arduino + HiTechnic motor controllers to physically move chess pieces on a board.

The Arduino acts as I2C master talking to LEGO NXT motor controllers. We had to hack the TWI clock speed down to ~9.6 kHz to make the HiTechnic controllers think they were talking to an NXT brick. Pretty hacky but it worked!

**Built:** 2017

---

## How It Works

The HiTechnic Motor Controller is designed to talk to a LEGO NXT brick over I2C at ~9600 baud. The Arduino's default TWI speed is 100 kHz — far too fast for the HiTechnic controller to accept.

### The TWI Clock Hack

To work around this, we manually lower the I2C clock rate by:

1. **Redefining `TWI_FREQ`** before including `Wire.h`:
   ```cpp
   #define TWI_FREQ 37390L  // ~38.4 kHz nominal, ~9.6 kHz effective
   ```

2. **Setting the TWI prescaler to 4** (TWPS0=1, TWPS1=0) by setting `TWSR |= (1 << TWPS0)` in `setup()` — instead of clearing the prescaler bits as the default Arduino Wire library does.

3. **Setting `TWBR = 206`** directly in `setup()` after `Wire.begin()`.

The resulting SCL frequency:
```
F_SCL = F_CPU / (16 + 2 * TWBR * 4^TWPS)
      = 16,000,000 / (16 + 2*206*4)
      = 16,000,000 / 1664
      ≈ 9615 Hz
```

This matches the NXT's ~9600 baud I2C speed, making the HiTechnic controller accept commands from the Arduino as if it were an NXT brick.

### Motor Control

- The HiTechnic Motor Controller sits at I2C address `0x05` (Wire library handles the R/W bit shift internally).
- Motor 1 power register: `0x45`, Motor 2 power register: `0x46`
- Power values: `-100` to `+100` (signed percentage)
- Motor 2 is physically reversed relative to Motor 1, so forward motion requires opposite sign values.
- Writing to mode register `0x44`/`0x47` selects: power-only, constant speed, or run-to-position modes.
- Encoder position registers (4 bytes, big-endian): M1 current `0x4C`, M2 current `0x50`; M1 target `0x40`, M2 target `0x48`

### Vision

A webcam + NI Vision Assistant is used to detect chess piece positions on the board. See `NI Vision Assistant Tutorial.pdf` for setup.

---

## Hardware

| Component | Description |
|-----------|-------------|
| Arduino Uno | I2C master, runs the motor control sketch |
| HiTechnic Motor Controller | I2C slave (addr `0x05`), drives two NXT motors |
| LEGO NXT Motors (×2) | Motor 1 = left, Motor 2 = right (reversed) |
| Breadboard Adapter (LEGO NXT) | Adapts NXT modular cable to breadboard-friendly pins |
| NXT Modular Sensor Cable | Connects adapter to HiTechnic controller |
| 9V Battery | Powers the HiTechnic controller |
| Webcam | Board vision — piece detection via NI Vision Assistant |

---

## Wiring

```
Arduino Uno          HiTechnic Motor Controller
-----------          --------------------------
A4 (SDA)   -------> SDA (via NXT breadboard adapter)
A5 (SCL)   -------> SCL (via NXT breadboard adapter)
5V         -------> VCC
GND        -------> GND

HiTechnic Motor Controller
--------------------------
Motor port 1  --> Left motor
Motor port 2  --> Right motor
```

> **Note:** The NXT modular cable carries SDA, SCL, 4.3V, and GND on a standard 6-pin RJ12 connector. The breadboard adapter breaks these out to standard 0.1" header pins.

---

## Files

```
chess-robot/
├── README.md                              — This file
├── .gitignore                             — Ignores Atmel Studio/Arduino build artifacts
├── HiTechnic-Motor-Controller-Specification.pdf  — HiTechnic register map & I2C protocol spec
├── NI Vision Assistant Tutorial.pdf       — Vision system setup guide
├── Documentation of Process.docx          — Project build log and process notes
└── ChessPlayingRobot/
    ├── Motor_Control_Success/
    │   └── Motor_Control_Success.ino      — ✅ Working Arduino sketch: I2C motor control
    │                                         with TWI clock hack, movement helpers (straight,
    │                                         turn, reverse), and encoder support
    └── chessbot/
        ├── chessBot.atsln                 — Atmel Studio solution file (opens both projects)
        └── chessbot/
            ├── Motor_Control_Success/
            │   ├── Sketch.cpp             — Atmel Studio port of the .ino; adds a Motor
            │   │                            class with encoder/position control
            │   └── Motor_Control_Success.cppproj
            └── arduinocore/               — Arduino core library source (bundled for
                                             Atmel Studio build)
```

---

## Building & Flashing

**Arduino IDE:**
1. Open `ChessPlayingRobot/Motor_Control_Success/Motor_Control_Success.ino`
2. Select board: Arduino Uno
3. Upload — no library changes needed; `TWI_FREQ` is redefined at the top of the sketch before `Wire.h` is included.

**Atmel Studio 6/7:**
1. Open `ChessPlayingRobot/chessbot/chessBot.atsln`
2. Build → the modified TWI settings are applied in `setup()` directly via register writes (`TWBR`/`TWSR`) rather than the `TWI_FREQ` macro approach.

---

## Key Registers (HiTechnic Motor Controller)

| Register | Description |
|----------|-------------|
| `0x00` | Firmware version (8 bytes, e.g. `"V2.0"`) |
| `0x08` | Manufacturer (8 bytes, e.g. `"Hitechnc"`) |
| `0x10` | Sensor type (8 bytes, e.g. `"MotorCon"`) |
| `0x44` | Motor 1 mode |
| `0x45` | Motor 1 power (−100 to +100) |
| `0x46` | Motor 2 power (−100 to +100) |
| `0x47` | Motor 2 mode |
| `0x40` | Motor 1 encoder target (4 bytes, big-endian) |
| `0x48` | Motor 2 encoder target (4 bytes, big-endian) |
| `0x4C` | Motor 1 encoder current (4 bytes, big-endian) |
| `0x50` | Motor 2 encoder current (4 bytes, big-endian) |

See `HiTechnic-Motor-Controller-Specification.pdf` for the full register map.
