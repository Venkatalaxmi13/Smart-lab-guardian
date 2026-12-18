# Smart Lab Guardian – Secure and Automated Laboratory Control System

## Project Overview

The **Smart Lab Guardian – Secure and Automated Laboratory Control System** is an embedded system developed using the **LPC2148 ARM7 microcontroller**. The main aim of this project is to improve laboratory security, automate device control, and provide safe operation of electrical and electronic equipment.

The system uses password-based authentication, Real-Time Clock (RTC) scheduling, an IR remote control, and an emergency shutdown mechanism. A 16x2 LCD displays system status and user information.

The system allows authorized users to access and control laboratory devices while ensuring that devices operate according to predefined time limits. In emergency situations, the system immediately switches OFF the connected devices and activates a buzzer alert.

## Objectives

- To provide secure laboratory access using password authentication.
- To automate laboratory device operation using RTC scheduling.
- To control devices using an IR remote.
- To provide an emergency shutdown facility.
- To display system status through an LCD.
- To reduce unnecessary power consumption.
- To improve laboratory safety and security.

## Hardware Components

| Component | Purpose |
|---|---|
| LPC2148 Microcontroller | Main controller of the system |
| 16x2 LCD | Displays system messages and device status |
| Matrix Keypad | Password entry and user input |
| RTC (Real-Time Clock) | Maintains current time for scheduling |
| LED 1 (Device 1) | Represents the first controlled device |
| LED 2 (Device 2) | Represents the second controlled device |
| Buzzer | Provides an emergency alert |
| Emergency Switch | Initiates emergency shutdown |
| RTC Edit Switch | Allows RTC time adjustment |
| TSOP1738 IR Receiver | Receives commands from an IR remote |

## Software Requirements

- Embedded C
- Keil µVision IDE
- Flash Magic
- LPC2148 Microcontroller
- Embedded C programming environment

## Main Features

1. **Password-Based Authentication:** Allows access only after successful password verification.
2. **RTC-Based Automation:** Controls devices according to predefined start and stop times.
3. **RTC Time Editing:** Allows the user to adjust the RTC time using an external interrupt.
4. **Emergency Shutdown:** Switches OFF both devices and activates the buzzer.
5. **IR Remote Control:** Controls devices through an IR remote using the TSOP1738 receiver.
6. **LCD Status Display:** Displays authentication messages, device status, and emergency alerts.

## Block Diagram

The block diagram represents the overall architecture of the Smart Lab Guardian system. The LPC2148 microcontroller acts as the central processing unit and interfaces with the keypad, LCD, RTC, IR receiver, emergency switch, buzzer, and controlled devices.

![Smart Lab Guardian Block Diagram](<block diagram/block diagram.jpeg>)

## Hardware Kit / Project Image

The following image shows the hardware kit used for implementing the Smart Lab Guardian project.

![Smart Lab Guardian Hardware Kit](<project images/hardware kit.jpeg>)

## Working Principle

### 1. System Initialization

Initially, the LPC2148 microcontroller initializes all the connected peripherals.

- LCD is initialized to display system messages.
- Keypad is configured to receive user input.
- RTC is initialized to maintain the current time.
- LED 1, LED 2, and buzzer are configured as output devices.
- External interrupts are configured for emergency shutdown and RTC time editing.
- TSOP1738 is initialized to receive IR remote signals.

After initialization, the system becomes ready for operation.

### 2. Password Authentication

- The user enters a password through the matrix keypad.
- The microcontroller scans the keypad and reads the entered characters.
- The entered password is compared with the predefined password.
- If the password matches, access is granted.
- If the password is incorrect, an access-denied message is displayed on the LCD.

This feature prevents unauthorized access to the laboratory control system.

### 3. RTC-Based Time Scheduling

- The RTC continuously maintains the current time.
- The LPC2148 reads the current time from the RTC.
- The current time is compared with the predefined start and stop times.
- When the scheduled operating time is reached, the system allows the devices to operate.
- After the scheduled stop time, the devices are switched OFF.

This feature provides automatic control of laboratory devices based on time.

### 4. RTC Time Editing

- An RTC edit switch is used to request time adjustment.
- When the switch is pressed, an external interrupt is generated.
- The interrupt service routine sets a flag for RTC editing.
- The main program checks the flag and performs the RTC editing operation.
- The updated time is stored in the RTC.

This feature allows the user to modify the scheduled time settings when required.

### 5. Emergency Shutdown

- An emergency switch is provided for immediate shutdown.
- When the emergency switch is pressed, an external interrupt is generated.
- The interrupt service routine sets the emergency flag.
- The main program checks the flag and performs the emergency operation.
- LED 1 and LED 2 are switched OFF.
- The buzzer is activated.
- The LCD displays the emergency status.

The LCD displays:

`EMERGENCY STOP`

`D1:OFF D2:OFF`

This feature helps protect the laboratory system during emergency situations.

### 6. IR Remote Control

- The TSOP1738 IR receiver receives signals from the IR remote.
- The received signal is processed by the LPC2148 microcontroller.
- The microcontroller decodes the IR address and command.
- Duplicate-command filtering is used to avoid repeated processing of the same remote command.
- Based on the received command, the corresponding device operation is performed.

This feature provides wireless control of laboratory devices.

### 7. LCD Status Monitoring

The 16x2 LCD provides information about the current system operation.

It displays:

- Password authentication status.
- Access granted or access denied messages.
- Device ON/OFF status.
- Emergency shutdown messages.
- RTC-related information.

The LCD helps the user monitor the system easily.

## Folder Structure

```text
Smart-Lab-Guardian/
│
├── block diagram/
│   └── block diagram.jpeg
│
├── project images/
│   └── hardware kit.jpeg
│
├── source code/
│   ├── mainprog.c
│   ├── kpm1.c
│   ├── lcd.c
│   ├── Initializations.c
│   ├── rtc.c
│   ├── EXINT.c
│   ├── time_check.c
│   ├── edit_rtc.c
│   ├── emergency.c
│   └── IR_Receiver.c
│
└── README.md
```

*The source code folder may also contain the required header files and other supporting files.*

## Applications

- Educational and engineering laboratories.
- Electronic equipment control systems.
- Automated laboratory management.
- Secure device access systems.
- Time-based electrical device control.

## Advantages

- Provides password-based security.
- Reduces manual device operation.
- Supports automatic time-based control.
- Provides emergency shutdown functionality.
- Supports wireless device control.
- Displays real-time system status.
- Improves laboratory safety and energy management.

## Future Enhancements

- Add RFID-based user authentication.
- Integrate IoT-based remote monitoring.
- Add mobile application control.
- Maintain user access logs.
- Add sensor-based fire and temperature detection.
- Implement cloud-based laboratory monitoring.

## Technologies Used

- **Microcontroller:** LPC2148 (ARM7)
- **Programming Language:** Embedded C
- **Development Environment:** Keil µVision
- **Hardware Interface:** LCD, Matrix Keypad, RTC, TSOP1738
- **Communication/Control:** IR Remote and External Interrupts

## Conclusion

The Smart Lab Guardian system provides a secure and automated approach to laboratory device management. By combining password authentication, RTC-based scheduling, IR remote control, and emergency shutdown, the system improves laboratory security and operational convenience.

The LPC2148 microcontroller coordinates all the connected peripherals and performs the required control operations. This project demonstrates the practical application of embedded systems in developing a smart, secure, and automated laboratory environment.

---

**Project Title:** Smart Lab Guardian – Secure and Automated Laboratory Control System

**Controller:** LPC2148 ARM7 Microcontroller

**Programming Language:** Embedded C
