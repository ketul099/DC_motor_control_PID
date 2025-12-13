# DC Motor Control using PID Controller

A PID (Proportional-Integral-Derivative) controller implementation for precise DC motor speed and position control.

## Overview

This project implements a closed-loop control system for DC motors using the PID algorithm. The system provides precise control of motor speed or position with real-time feedback from an encoder, ensuring accurate and stable performance.

## What is PID Control?

PID control is a feedback mechanism that continuously calculates an error value as the difference between a desired setpoint and a measured process variable. The controller attempts to minimize the error by adjusting the process control inputs.

### PID Components

- **P (Proportional)**: Reacts to current error
  - Higher Kp = faster response but more overshoot
  - Too high = oscillations and instability

- **I (Integral)**: Eliminates steady-state error
  - Accumulates past errors
  - Removes offset but can cause overshoot

- **D (Derivative)**: Predicts future error
  - Dampens overshoot and oscillations
  - Improves stability and settling time

## Features

- Real-time PID control for DC motor
- Speed or position control modes
- Encoder feedback for closed-loop control
- Adjustable PID parameters (Kp, Ki, Kd)
- Serial interface for monitoring and tuning
- Optional LCD display for real-time status
- Motor direction control (forward/reverse)

## Hardware Requirements

### Essential Components
- Arduino Uno/Nano or compatible microcontroller
- DC Motor with encoder (recommended: 300-1000 PPR)
- Motor Driver (L298N, L293D, or TB6612FNG)
- Power supply (6-12V for motor)
- Rotary encoder (if not built into motor)

### Optional Components
- Potentiometer (for setpoint adjustment)
- LCD Display (16x2 or 20x4)
- Push buttons (for mode selection)

## Software Requirements

- Arduino IDE (1.8.0 or later)
- PID Library by Brett Beauregard
- Encoder Library (optional, for better encoder handling)

## Installation

1. Clone this repository:
```bash
git clone https://github.com/ketul099/DC_motor_control_PID.git
cd DC_motor_control_PID
```

2. Install required Arduino libraries:
   - PID_v1 library
   - Encoder library (if used)

3. Open the `.ino` file in Arduino IDE

4. Connect your hardware according to the circuit diagram

5. Upload the code to your Arduino

## Circuit Connections

### Motor Driver Connections
```
Arduino Pin → Motor Driver
D5 (PWM)    → Enable Pin (Speed Control)
D6          → Input 1 (Direction)
D7          → Input 2 (Direction)
```

### Encoder Connections
```
Encoder A   → Arduino Pin 2 (Interrupt)
Encoder B   → Arduino Pin 3 (Interrupt)
```

### Optional Components
```
Potentiometer → A0 (Setpoint control)
LCD SDA       → A4
LCD SCL       → A5
```

## Usage

### Basic Operation

1. **Upload the code** to your Arduino
2. **Open Serial Monitor** (9600 baud)
3. **Set desired speed/position** via serial commands or potentiometer
4. **Monitor performance** through serial output or LCD

### Serial Commands

```
s100    - Set speed to 100 RPM
p500    - Set position to 500 encoder counts
kp0.5   - Set Kp to 0.5
ki0.1   - Set Ki to 0.1
kd0.01  - Set Kd to 0.01
report  - Display current status
stop    - Stop the motor
```

## PID Tuning Guide

### Step 1: Start with P Control Only
```cpp
Kp = 1.0;
Ki = 0.0;
Kd = 0.0;
```
- Increase Kp until motor oscillates
- Reduce by 30-50%

### Step 2: Add Integral Control
```cpp
Ki = Kp / 10;  // Start with this ratio
```
- Gradually increase Ki to eliminate steady-state error
- Watch for overshoot

### Step 3: Add Derivative Control
```cpp
Kd = Kp * 0.1;  // Start with this ratio
```
- Increase Kd to reduce overshoot
- Too much causes noise amplification

### Ziegler-Nichols Method

1. Set Ki = 0 and Kd = 0
2. Increase Kp until sustained oscillation occurs (Critical Gain = Ku)
3. Measure oscillation period (Tu)
4. Calculate:
   ```
   Kp = 0.6 * Ku
   Ki = 1.2 * Ku / Tu
   Kd = 0.075 * Ku * Tu
   ```

## Code Structure

```
DC_motor_control_PID/
│
├── DC_motor_control_PID.ino  # Main Arduino sketch
├── config.h                   # Configuration parameters
├── motor_control.cpp          # Motor control functions
├── encoder_read.cpp           # Encoder reading functions
├── pid_controller.cpp         # PID algorithm
│
├── examples/
│   ├── speed_control.ino      # Speed control example
│   └── position_control.ino   # Position control example
│
├── schematics/
│   └── circuit_diagram.png    # Wiring diagram
│
└── README.md                  # This file
```

## Configuration Parameters

Edit these values in `config.h`:

```cpp
// PID Parameters
#define KP 1.0        // Proportional gain
#define KI 0.1        // Integral gain
#define KD 0.01       // Derivative gain

// Motor Parameters
#define MAX_PWM 255        // Maximum PWM value
#define ENCODER_PPR 360    // Encoder pulses per revolution
#define SAMPLE_TIME 100    // PID sample time (ms)

// Pin Definitions
#define MOTOR_PWM 5
#define MOTOR_DIR1 6
#define MOTOR_DIR2 7
#define ENCODER_A 2
#define ENCODER_B 3
```

## Performance Metrics

Example performance with default tuning:
- **Rise Time**: < 200ms
- **Settling Time**: < 500ms
- **Overshoot**: < 10%
- **Steady-State Error**: < 1%

## Troubleshooting

### Motor doesn't move
- Check power supply voltage
- Verify motor driver connections
- Test with direct PWM without PID

### Excessive oscillation
- Reduce Kp
- Increase Kd
- Check for mechanical backlash

### Steady-state error
- Increase Ki
- Check encoder mounting
- Verify encoder connections

### Motor responds slowly
- Increase Kp
- Reduce sample time
- Check motor power supply

### Encoder count errors
- Check encoder wiring
- Use interrupt pins
- Add pull-up resistors if needed

## Example Output

```
=== DC Motor PID Control ===
Target: 1000 RPM
Current: 998 RPM
Error: 2
PID Output: 145
Kp=1.5, Ki=0.2, Kd=0.05
Status: Running
```

## Applications

- Robotic arm joint control
- CNC machine axis control
- Camera gimbal stabilization
- Conveyor belt speed control
- Automated positioning systems
- Line following robots

## Advanced Features

### Anti-Windup
Prevents integral term from accumulating when output is saturated:
```cpp
if (output < MIN_OUTPUT || output > MAX_OUTPUT) {
    integral = constrain(integral, -100, 100);
}
```

### Derivative Filtering
Reduces noise in derivative term:
```cpp
filtered_derivative = 0.7 * filtered_derivative + 0.3 * derivative;
```

## References

- [PID Control Theory](https://en.wikipedia.org/wiki/PID_controller)
- [Arduino PID Library](https://playground.arduino.cc/Code/PIDLibrary/)
- [Ziegler-Nichols Tuning Method](https://en.wikipedia.org/wiki/Ziegler%E2%80%93Nichols_method)

## Contributing

Contributions are welcome! Please feel free to submit pull requests or open issues for improvements.


## Author

Ketul - ketul099
## Acknowledgments

- Brett Beauregard for the Arduino PID library
- Arduino community for encoder examples

---

⭐ If you find this project useful, please give it a star!
