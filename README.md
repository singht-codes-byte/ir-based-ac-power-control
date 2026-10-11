# IR-Based AC Power Control

This project demonstrates an AC power control system driven by an infrared (IR) remote using a microcontroller-based design. It is intended for home appliances such as fans, lights, and other loads that can be switched or dimmed through an RC5-based IR protocol.

## Overview

The system uses an 8051-family microcontroller to:
- receive commands from an IR remote,
- decode RC5 remote codes,
- control AC loads via relay / zero-cross switching,
- adjust AC load brightness or fan speed using pulse-width control,
- display speed/status information on a 7-segment display.

## Features

- IR remote controlled AC appliance switching
- RC5 decoding logic for remote commands
- On/off control for multiple appliances
- Variable speed / brightness control for selected loads
- 7-segment display for output indication
- Zero-cross timing based switching logic for safer AC control

## High-Level Design

![High-level design](block%20diagram.bmp)

## Circuit Diagram

![Circuit diagram](bmp%20ckt.bmp)

## Hardware Components

- AT89C51 / 8051-compatible microcontroller
- IR receiver module
- RC5 remote control
- AC switching outputs (relay or TRIAC driven stages)
- 7-segment display
- 11.0592 MHz crystal oscillator
- Supporting transistors, resistors, and power circuitry

## Build and Usage

This project is designed for use with Keil µVision (8051 development environment). To build the project:

1. Open [prj_Taj.Uv2](prj_Taj.Uv2) in Keil µVision.
2. Ensure the target device and toolchain match the microcontroller used.
3. Compile and flash the firmware onto the board.
4. Power the system and use the RC5 remote control to operate the AC loads.

## Notes

- The firmware expects an RC5 protocol remote with compatible button codes.
- Timing is critical because the IR decoding and zero-cross control logic depend on accurate timer configuration.
- The default implementation uses a system clock of 11.0592 MHz, which is reflected in the timer constants.
