# ERAU Prescott - Microprocessor Systems Labs

This repository contains lab assignments, hardware integrations, and firmware projects developed for the **Microprocessor Systems Laboratory** course at **Embry-Riddle Aeronautical University, Prescott**. 

The projects focus on low-level programming, register-level configuration, and peripheral management using the ARM Cortex-M4 architecture.

---

## 🛠️ Tech Stack & Hardware

* **Languages:** C, Assembly
* **Microcontroller:** Tiva C Series TM4C123G Development Board (ARM Cortex-M4)
* **Development Environment:** IAR Embedded Workbench
* **Test & Measurement Equipment:** Oscilloscopes, Digital Multimeters
* **Peripherals & Protocols:** GPIO, UART, ADC, Analog Comparator, I2C, PWM, Timers & Interrupts, OLED Display, SensorLib, GRLIB, and Servo Control
---

## 📁 Repository Structure

```text
.
├── myHello/                  # Lab 1 - Introduction to IAR workspace and GPIO toggle
├── my_uart_echo/             # Lab 2 - Serial communication and baud rate configuration
├── my_ADC_lab3/              # Lab 3 - Analog signal sampling and conversion
├── myTimers/                 # Lab 4 - Hardware timer configuration and ISR handling
├── myTimersAssembly/         # Lab 5 - Hardware timer configuration and ISR handling using assembly
├── myInterrupts/             # Lab 6 - Interrupt-driven UART, GPIO, and analog comparator
├── myStepperMotor/           # Lab 7 - Stepper motor control using timers, GPIO, ADC, and UART
├── lab8/                     # Lab 8 - MPU-9150 accelerometer bubble-level game
├── robotic_arm/              # Class project - UART-controlled robotic arm using PWM servos
└── common/                   # Shared header files, startup files, and driver libraries
```

## 🔬 Lab Overviews

### Lab 1: IDE & Hello World with Blinky
* **Objective:** Set up the IAR Embedded Workbench toolchain, configure project settings, and control GPIO pins to blink onboard LEDs.
* **Key Concepts:** Memory-mapped register access, clock gating, and digital output configuration.

### Lab 2: UART Communication
* **Objective:** Establish asynchronous serial communication between the TM4C123G board and a host terminal using UART peripherals.
* **Key Concepts:** Baud rate generation, data framing, transmit/receive FIFO management, and polling-based serial I/O.

### Lab 3: Analog-to-Digital Converters (ADC)
* **Objective:** Configure the internal ADC module to sample analog voltage inputs and process the digital results.
* **Key Concepts:** Sample sequencers, reference voltages, trigger sources, and digital data scaling.

### Lab 4: Timers (Interrupts)
* **Objective:** Implement General-Purpose Timer blocks to generate precise time delays and service asynchronous events via Interrupt Service Routines (ISRs).
* **Key Concepts:** Periodic timer mode, reload registers, NVIC (Nested Vectored Interrupt Controller) configuration, and ISR priority.

### Lab 5: Assembly Language (ISR)
* **Objective:** Optimizing the ISR from Lab 4 using assembly, and getting rid of branching, MOVS, and ADDS.
* **Key Concepts:** Implement assembly knowledge learned in class on a microcontroller.

### Lab 6: Peripheral Interrupts and Analog Comparator
* **Objective:** Implement interrupt-driven processing for UART input, GPIO pushbuttons, and the TM4C123G analog comparator.
* **Key Concepts:** Interrupt Service Routines (ISRs), NVIC configuration, static and dynamic interrupt-vector registration, GPIO interrupts, UART interrupts, analog voltage crossings, and interrupt-driven I/O.
* **Hardware:** DK-TM4C123G board, pushbuttons, potentiometer, photodiode, OLED display, and onboard LED.
* **Functionality:** Display a startup splash screen, blink an LED as a heartbeat, count pushbutton presses, process UART menu commands, and detect rising or falling analog signals using the comparator.
* **Additional Requirements:** Configure interrupt vectors both statically through `startup_ewarm.c` and dynamically using `IntRegister()`. Display the button count, last button pressed, analog crossing count, and bright/dark status on the OLED.

### Lab 7: Stepper Motor Operations
* **Objective:** Control a four-phase unipolar stepper motor using the TM4C123G Development Board in constant-velocity and potentiometer-follower modes.
* **Key Concepts:** Timer interrupts, GPIO output buses, ADC sampling, UART commands, motor drive sequences, RPM calculations, and external motor-driver circuits.
* **Hardware:** DK-TM4C123G board, Applied Motion 5017-013 stepper motor, ULN2803A Darlington transistor array, potentiometer, 6 V power supply, OLED display, and Analog Discovery.
* **Constant-Velocity Mode:** Rotate the motor forward or backward at a selected RPM, increase or decrease the speed through UART commands, display the current RPM on the OLED, switch between two drive patterns, and stop the motor by deactivating all coils.
* **Follower Mode:** Use the ADC to read a potentiometer and rotate the stepper motor proportionally to the potentiometer’s position over approximately one full rotation.
* **Drive Patterns:** Implement two stepper-motor drive patterns, such as full-step, half-step, or wave drive, and allow the pattern to be changed during runtime.
* **Safety and Verification:** Use the ULN2803A to drive the motor coils, connect the motor’s common wires to a 6 V supply, share a common ground with the microcontroller, and verify GPIO drive signals with the Analog Discovery before connecting the motor.

### Lab 8: 3-Axis Accelerometer Mini-Game
* **Objective:** Interface with the MPU-9150 accelerometer on the DK-TM4C123G board using TivaWare SensorLib and create a bubble-level-style game.
* **Key Concepts:** I2C communication, SensorLib callbacks, accelerometer data acquisition, moving averages, OLED graphics, timer interrupts, UART commands, and embedded game-state management.
* **Hardware and Libraries:** DK-TM4C123G board, onboard MPU-9150 motion sensor, OLED display, TivaWare SensorLib, and Graphics Library (GRLIB).
* **Numerical Mode:** Continuously read the accelerometer and display the current X, Y, and Z acceleration data on the OLED and/or through UART.
* **Graphic Game Mode:** Display a cross and a moving bubble on the OLED. The bubble position is controlled by averaged accelerometer readings.
* **Game Functionality:** Run each game session for 30 seconds, display the remaining time and score, and increase the score whenever the bubble center matches the cross.
* **User Controls:** Provide a menu option to switch between numerical data and graphic game mode, display a credits screen at startup and on demand, and restart the game through a UART command or pushbutton.
* **Interrupts and Communication:** Use the I2C3 interrupt service routine and MPU-9150 callback system to receive sensor data efficiently. Use a one-second timer interrupt to manage the game countdown.

## 🤖 Class Project: Robotic Arm

This project was completed as an additional class exercise and is not part of the official laboratory sequence. It applies several microcontroller concepts to control a multi-servo robotic arm using the TM4C123G board.

* **Objective:** Control a robotic arm through UART commands by generating PWM signals for multiple servo motors.
* **Hardware and Software:** TM4C123G Development Board, four servo motors, OLED display, UART terminal, TivaWare Peripheral Driver Library, and PWM peripherals.
* **Servo Control:** The project controls four servo functions:
  * Forward and backward movement
  * Left and right movement
  * Up and down movement
  * Opening and closing the claw
* **UART Interface:** Commands received through UART adjust each servo position incrementally. The terminal menu provides commands for movement, claw control, menu display, and clearing the terminal.
* **PWM Configuration:** PWM generators are configured to produce the timing signals required by the servo motors. Each servo has a defined position range to prevent movement beyond its intended limits.
* **OLED Feedback:** The OLED displays the robotic-arm project title and UART connection instructions.
* **Key Concepts:** UART interrupts, PWM generation, servo positioning, command processing, peripheral initialization, and embedded-system hardware control.
  
## 🚀 Getting Started

### Prerequisites
* Install **IAR Embedded Workbench for ARM**.
* Install the Texas Instruments TivaWare driver library for the TM4C series.
* Connect your TM4C123G Development Board to your PC via USB (In-Circuit Debug Interface).

### Building and Flashing
1. Clone the repository:
   ```bash
   git clone https://github.com/stavshaham/erau-microprocessor-labs.git
   ```
2. Open the desired lab `.eww` workspace file in IAR Embedded Workbench.
3. Set the desired lab project to Active (Right-Click --> Set as Active).
4. Clean the build, then build (`Make`) the program.
5. Download the project to the microcontroller (`Project --> Download --> Download Active Application`) to flash the code to the TM4C123G microcontroller and step through execution.
6. Click the reset button on the microcontroller.

---

## 👤 Author

* **Stav Shaham**
* Software Engineering | Embry-Riddle Aeronautical University, Prescott (Class of 2028)
