# SMART LAB GUARDIAN
## Secure and Automated Laboratory Control System

---

## 1. Project Overview

Smart Lab Guardian is an embedded-based security and automation system developed using the LPC2148 (ARM7) microcontroller. The main objective of this project is to improve laboratory security, automate device operations, and provide emergency protection.

The system integrates password-based authentication, RTC-based scheduling, infrared remote control, and emergency shutdown functionality. It controls two laboratory devices based on predefined time boundaries and user commands.

## 2. Objectives

- To provide secure laboratory access through password authentication.
- To automate laboratory device operations.
- To control devices based on predefined RTC timings.
- To provide emergency shutdown functionality.
- To enable remote operation using an IR remote.
- To reduce unnecessary power consumption.
- To improve laboratory safety and security.

## 3. Hardware Components

| Component | Purpose |
|---|---|
| LPC2148 | Main microcontroller |
| 16×2 LCD | Displays system information |
| Matrix Keypad | Password entry and user interaction |
| LED 1 | Represents Device 1 |
| LED 2 | Represents Device 2 |
| Buzzer | Emergency indication |
| Emergency Switch | Emergency shutdown |
| RTC | Real-time clock monitoring |
| RTC Edit Switch | RTC time modification |
| TSOP1738 | IR signal reception |

## 4. Software Requirements

- Embedded C Programming
- Keil µVision IDE
- Flash Magic
- Windows Operating System

## 5. Main Features

- **Password Authentication:** Provides secure access using a matrix keypad.
- **Automatic Device Control:** Controls two laboratory devices using LED indicators.
- **RTC-Based Scheduling:** Automatically manages device operation according to predefined time boundaries.
- **RTC Time Editing:** Allows modification of RTC settings.
- **Emergency Shutdown:** Switches OFF both devices and activates the buzzer during emergencies.
- **IR Remote Control:** Enables remote-based device operation using TSOP1738.
- **LCD Monitoring:** Displays authentication messages, device status, and emergency alerts.

## 6. Working Principle

The Smart Lab Guardian system uses the LPC2148 microcontroller as its central processing unit to control and coordinate all connected peripherals.

### Step 1: System Initialization
When the power supply is switched ON, the LPC2148 initializes the LCD, matrix keypad, RTC, LEDs, buzzer, external interrupts, and TSOP1738 IR receiver. The system then enters its normal operating mode.

### Step 2: Password Authentication
The user enters a password through the matrix keypad. The microcontroller scans the keypad rows and columns, reads the entered password, and compares it with the predefined password. If the password matches, access is granted; otherwise, an access-denied message is displayed on the LCD.

### Step 3: RTC-Based Device Scheduling
The RTC continuously maintains the current time. The LPC2148 reads the RTC values and compares them with predefined start and stop time boundaries. Based on the comparison, the two laboratory devices are controlled automatically.

### Step 4: RTC Time Editing
The RTC edit switch generates an external interrupt when pressed. The corresponding interrupt service routine sets a flag, and the main program uses this flag to enter the RTC editing operation. The user can modify the time settings as required.

### Step 5: Emergency Shutdown
When the emergency switch is pressed, an external interrupt is generated. The LPC2148 detects the emergency condition, switches OFF both devices, activates the buzzer, and displays an emergency alert on the LCD.

### Step 6: IR Remote Control
The TSOP1738 receives infrared signals from the remote control and sends the demodulated signals to the LPC2148. The microcontroller decodes the received address and command and performs the corresponding device-control operation.

### Step 7: Status Monitoring
The LCD continuously provides relevant system information, including authentication status, device conditions, and emergency messages. The LEDs indicate the ON/OFF status of the two laboratory devices.

Thus, all the modules work together to provide secure access, automatic device scheduling, remote operation, and emergency protection.

## 7. Block Diagram

The LPC2148 microcontroller acts as the central controller and interfaces with the following modules.

**Input Modules:**
- Matrix Keypad
- Emergency Switch
- RTC Edit Switch
- TSOP1738 IR Receiver
- RTC

**Output Modules:**
- LCD Display
- LED 1 (Device 1)
- LED 2 (Device 2)
- Buzzer

## 8. Project Folder Structure

```text
Smart-Lab-Guardian/
│
├── block diagram/
│   └── System_Block_Diagram
│
├── project images/
│   └── Project_Output_Images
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
│   ├── IR_Receiver.c
│   └── Header_Files/
│
└── README.md
```

## 9. Applications

- Educational Laboratories
- Electronics Laboratories
- Research Laboratories
- Industrial Testing Laboratories
- Automated Laboratory Environments

## 10. Advantages

- Improves laboratory security.
- Reduces manual intervention.
- Provides automatic device scheduling.
- Supports emergency shutdown.
- Enables convenient remote control.
- Reduces unnecessary energy consumption.
- Provides a user-friendly interface.

## 11. Future Enhancements

- Biometric authentication.
- IoT-based laboratory monitoring.
- Mobile application integration.
- Remote status monitoring.
- Real-time emergency notifications.

## 12. Conclusion

Smart Lab Guardian provides a secure and automated solution for laboratory management using embedded system technology. By integrating password authentication, RTC-based scheduling, IR remote control, and emergency protection, the system improves laboratory security, operational efficiency, and safety.

## 13. Technologies Used

- **Microcontroller:** LPC2148 (ARM7)
- **Programming Language:** Embedded C
- **IDE:** Keil µVision
- **Hardware Interfacing:** GPIO, LCD, Matrix Keypad, RTC, External Interrupts, IR Receiver
- **Domain:** Embedded Systems

---

**Project Title:** Smart Lab Guardian – Secure and Automated Laboratory Control System

**Project Domain:** Embedded Systems

**Controller:** LPC2148 ARM7 Microcontroller
