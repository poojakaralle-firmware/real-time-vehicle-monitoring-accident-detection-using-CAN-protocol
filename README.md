# real-time-vehicle-monitoring-accident-detection-using-CAN-protocol
A CAN-based vehicle monitoring and accident detection system using LPC2129 ARM7, MCP2551, and MMA7660 accelerometer. Implements multi-node CAN communication, fuel monitoring using ADC, indicator control, I2C sensor interfacing, and LCD display using Embedded C.

## Table of Contents

1. [Overview](#overview)
2. [Objectives](#objectives)
3. [Features](#features)
4. [System Architecture](#system-architecture)
   - [Block Diagram](#block-diagram)
   - [Node Description](#node-description)
     - [Main Node](#main-node)
     - [Indicator Node](#indicator-node)
     - [Fuel Node](#fuel-node)
5. [Hardware Requirements](#hardware-requirements)
6. [Software Requirements](#software-requirements)
7. [Hardware Connections](#hardware-connections)
   - [Main Node](#main-node-1)
   - [Fuel Node](#fuel-node-1)
   - [Indicator Node](#indicator-node-1)
   - [CAN Bus Connections](#can-bus-connections)
8. [Communication Protocols](#communication-protocols)
   - [CAN Communication](#1-controller-area-network-can)
   - [I2C Communication](#2-i2c-communication)
   - [ADC](#3-analog-to-digital-conversion-adc)
9. [How It Works](#how-it-works)
10. [Accident Detection](#accident-detection)
11. [Expected Output](#expected-output)
12. [Applications](#applications)
13. [Future Enhancements](#future-enhancements)
14. [Learning Outcomes](#learning-outcomes)
15. [Author](#author)

# Real-Time Vehicle Monitoring and Accident Detection Using CAN
## Overview

The **Real-Time Vehicle Monitoring and Accident Detection System** is an embedded systems project developed using the LPC2129 (ARM7) microcontroller and Controller Area Network (CAN) protocol.

The system monitors important vehicle parameters such as fuel level, indicator status and acceleration. It uses three independent CAN nodes — Main Node, Indicator Node and Fuel Node — to establish communication and perform distributed vehicle monitoring.

The Main Node interfaces with an MMA7660 three-axis accelerometer to monitor vehicle movement and detect abnormal acceleration conditions. The Fuel Node measures fuel level using the internal ADC and transmits the calculated fuel percentage to the Main Node. The Indicator Node receives CAN commands and controls the corresponding indicator LEDs.

An LCD connected to the Main Node displays vehicle information and system status.

## Objectives

- Monitor vehicle fuel level in real time.
- Detect abnormal acceleration and sudden impact using an accelerometer.
- Generate accident alerts based on predefined threshold conditions.
- Control left and right indicators using external interrupts.
- Establish communication between multiple microcontroller nodes using CAN.
- Display vehicle monitoring information on an LCD.

## Features

- Three-node CAN communication architecture.
- LPC2129 ARM7 microcontroller-based implementation.
- CAN communication using MCP2551 transceivers.
- Fuel monitoring using the on-chip 10-bit ADC.
- Three-axis acceleration monitoring using MMA7660.
- I2C-based accelerometer interfacing.
- External interrupt-based indicator control.
- LCD-based real-time vehicle parameter display.
- Embedded C firmware development.

## System Architecture

The project consists of three independent microcontroller nodes connected through a common CAN bus.

### Block Diagram

![System Architecture](architecture.png)

### Node Description

**1. Main Node**

The Main Node acts as the central controller of the system.

- Initializes CAN, I2C, LCD and external interrupts.
- Reads X, Y and Z axis acceleration values from MMA7660.
- Monitors acceleration values against predefined thresholds.
- Generates an accident alert when abnormal conditions are detected.
- Processes external interrupts from indicator switches.
- Transmits indicator commands to the Indicator Node.
- Receives fuel information from the Fuel Node.
- Displays vehicle parameters and system status on the LCD.

**2. Indicator Node**

The Indicator Node controls the vehicle indicator outputs.

- Continuously monitors CAN messages from the Main Node.
- Identifies received messages using CAN identifiers.
- Decodes left and right indicator commands.
- Controls the corresponding LEDs through GPIO pins.

**3. Fuel Node**

The Fuel Node monitors the vehicle fuel level.

- Reads analog voltage from the fuel gauge using the internal ADC.
- Converts ADC readings into fuel percentage.
- Transmits fuel information to the Main Node through CAN.
- Enables real-time fuel monitoring on the LCD.

## Hardware Requirements

| Component | Description |
|---|---|
| LPC2129 | ARM7 microcontroller |
| MCP2551 | CAN transceiver |
| MMA7660 | Three-axis accelerometer |
| LCD | Vehicle parameter display |
| LEDs | Indicator status representation |
| Fuel Gauge | Fuel-level sensing |
| Switches | External interrupt inputs |
| USB-to-UART Converter | Serial communication and debugging |

## Software Requirements

- Embedded C Programming
- Keil µVision IDE / Keil C Compiler
- Flash Magic
- LPC2129 device support files
- UART terminal software (for serial debugging, if used)

## Hardware Connections

### Main Node

| Peripheral | LPC2129 Pin |
|---|---|
| CAN1 TX | P0.25 |
| CAN1 RX | As configured in the CAN pin multiplexing |
| MMA7660 SDA | P0.3 |
| MMA7660 SCL | P0.2 |
| External Interrupt 0 | P0.1 |
| External Interrupt 2 | P0.7 |
| LCD | As defined in LCD interface header |

### Fuel Node

| Peripheral | LPC2129 Pin |
|---|---|
| Fuel Gauge Analog Output | P0.28 / AD1.1 (AIN1) |
| CAN TX/RX | As configured in CAN pin multiplexing |

### Indicator Node

| Peripheral | LPC2129 Pin |
|---|---|
| Left Indicator LEDs | As defined in indicator GPIO configuration |
| Right Indicator LEDs | As defined in indicator GPIO configuration |
| CAN TX/RX | As configured in CAN pin multiplexing |


### CAN Bus Connections

- Connect CANH of all CAN transceivers to the common CANH line.
- Connect CANL of all CAN transceivers to the common CANL line.
- Connect the CAN transceiver logic-side TXD and RXD pins to the corresponding microcontroller CAN pins.
- Provide a common reference ground.
- Use 120Ω termination resistors at both physical ends of the CAN bus.

## Communication Protocols

### 1. Controller Area Network (CAN)

CAN is used for communication between the Main Node, Indicator Node and Fuel Node.

**CAN Configuration:**

| Parameter | Value |
|---|---|
| CAN Controller | LPC2129 CAN1 |
| CAN Transceiver | MCP2551 |
| CAN Bit Rate | 125 kbps |
| Peripheral Clock | 15 MHz |
| Communication | Differential, two-wire bus |

**Working:**

1. The Main Node transmits indicator commands to the Indicator Node.
2. The Indicator Node receives the CAN message and controls the corresponding LEDs.
3. The Fuel Node transmits the calculated fuel percentage to the Main Node.
4. The Main Node receives the fuel data and displays it on the LCD.

### 2. I2C Communication

I2C is used for interfacing the MMA7660 accelerometer with the Main Node.

| Signal | Function |
|---|---|
| SDA | Serial Data |
| SCL | Serial Clock |

The Main Node acts as the I2C master, while the MMA7660 operates as the I2C slave.

The microcontroller reads acceleration data from the sensor registers and processes the X, Y and Z axis values.

### 3. Analog-to-Digital Conversion (ADC)

The Fuel Node uses the internal 10-bit ADC of the LPC2129 to measure the analog voltage from the fuel gauge.

The ADC converts the analog input into a digital value ranging from 0 to 1023.

**Fuel Percentage Calculation:**

```c
fuel_percentage = (adc_value * 100) / 1023;
```

The calculated percentage is transmitted to the Main Node through CAN.

## How It Works

The overall system operates through the following sequence:

1. All three LPC2129 nodes initialize their respective peripherals.
2. The Main Node reads acceleration data from the MMA7660 through I2C.
3. The Main Node checks acceleration values against predefined thresholds to identify abnormal movement.
4. If an accident condition is detected, the system generates an alert.
5. When an indicator switch is activated, an external interrupt is generated at the Main Node.
6. The Main Node transmits the corresponding indicator command through CAN.
7. The Indicator Node receives the command and activates the appropriate LED.
8. The Fuel Node continuously reads the fuel gauge voltage through ADC.
9. It calculates the fuel percentage and transmits the value through CAN.
10. The Main Node receives the fuel information and displays it on the LCD.

## Accident Detection

The MMA7660 accelerometer monitors acceleration along three axes:

- X-axis
- Y-axis
- Z-axis

The Main Node reads the sensor values and compares them against predefined threshold conditions.

When abnormal acceleration or sudden impact is detected, the system generates an accident alert.

**Note:** This prototype demonstrates threshold-based accident detection and alert generation. It is not a certified automotive airbag deployment system.

## Expected Output

The system demonstrates the following functions:

- LCD displays vehicle monitoring information.
- Fuel percentage is received from the Fuel Node and displayed.
- Left and right indicator LEDs respond to switch commands.
- Accelerometer readings are monitored continuously.
- Abnormal acceleration conditions generate an accident alert.
- All three nodes exchange information through CAN communication.

## Applications

- Automotive embedded systems.
- Vehicle monitoring systems.
- Distributed electronic control units (ECUs).
- CAN-based communication networks.
- Accident detection and vehicle safety prototypes.
- Embedded hardware and firmware development.

## Future Enhancements

- Integration of a GPS module for vehicle location tracking.
- GSM-based accident notification.
- Improved accident detection using calibrated acceleration and orientation data.
- Real-time vehicle data logging.
- Integration of additional automotive sensors.
- Implementation of fault monitoring and CAN communication timeout detection.

## Learning Outcomes

Through this project, practical knowledge was gained in:

- Embedded C programming.
- ARM7 LPC2129 microcontroller architecture.
- GPIO and pin multiplexing.
- ADC interfacing.
- I2C communication.
- CAN protocol and multi-node communication.
- External interrupt configuration.
- Sensor interfacing.
- LCD interfacing.
- Embedded hardware debugging.

## Author
Puja Karale E&TC|Embedded Systems Enthusiast

**Embedded Systems Project**

**Technologies:** Embedded C | ARM7 | LPC2129 | CAN | I2C | ADC | Keil µVision
