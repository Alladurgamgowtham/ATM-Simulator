# ATM Simulator

**ARM7 LPC21xx | Embedded C | LCD | 4×4 Keypad | RTC | UART | External Interrupt**

## Table of Contents

- [Project Overview](#project-overview)
- [Aim and Objectives](#aim-and-objectives)
- [Key Features](#key-features)
- [ATM Operations](#atm-operations)
- [System Block Diagram](#system-block-diagram)
- [Hardware Requirements](#hardware-requirements)
- [Pin Configuration](#pin-configuration)
- [Software Requirements](#software-requirements)
- [Firmware Architecture](#firmware-architecture)
- [Project Workflow](#project-workflow)
- [Module Description](#module-description)
- [Repository Structure](#repository-structure)
- [Build and Execution](#build-and-execution)
- [Testing Checklist](#testing-checklist)
- [Technical Skills Demonstrated](#technical-skills-demonstrated)
- [Limitations](#limitations)
- [Future Enhancements](#future-enhancements)
- [Conclusion](#conclusion)

---

## Project Overview

The ATM Simulator is an embedded application developed using Embedded C and an ARM7 LPC21xx microcontroller. It demonstrates the basic operations of an Automated Teller Machine (ATM) through a keypad-based interface, LCD display and UART communication.

The user enters an account number and PIN through a 4×4 matrix keypad. After successful login, the system provides a menu for balance enquiry, cash withdrawal, cash deposit, PIN change and transaction-history viewing.

The application uses the microcontroller's Real-Time Clock (RTC) to associate transactions with date and time information. Transaction details are transmitted to a computer through UART0. An external interrupt (EINT1) provides access to the date and time configuration menu.

This project demonstrates peripheral interfacing, GPIO operations, keypad scanning, LCD control, RTC handling, interrupt programming and serial communication.

## Aim and Objectives

**Aim:** To develop a microcontroller-based ATM simulation system that performs basic banking operations using Embedded C and peripheral interfacing.

**Objectives:**

- Implement account-number and PIN-based login.
- Provide a menu-driven interface using a 4×4 keypad.
- Display prompts and transaction information on a 16×2 LCD.
- Perform balance enquiry, deposit and withdrawal operations.
- Allow the user to change the PIN.
- Maintain a limited transaction history during program execution.
- Add date and time information to transaction records using the RTC.
- Transmit transaction details to a computer through UART0.
- Use an external interrupt to request RTC date and time configuration.

## Key Features

| Feature | Description |
|---|---|
| User authentication | Account number and PIN verification |
| Login attempt handling | Counts invalid PIN attempts and displays a warning after three failures |
| Balance enquiry | Displays the available account balance |
| Cash withdrawal | Checks the available balance before deducting the entered amount |
| Cash deposit | Adds the entered amount to the account balance |
| PIN change | Verifies the old PIN before accepting a new PIN |
| Transaction history | Keeps up to 10 transaction records in RAM |
| RTC timestamp | Associates date and time with transaction records |
| LCD interface | Displays menus, prompts and operation status |
| Keypad interface | Accepts numeric input and menu selections |
| UART communication | Sends login, transaction and logout information to a serial terminal |
| External interrupt | Requests access to RTC date and time settings |

## ATM Operations

### 1. Login

- The LCD displays the ATM welcome screen.
- The user enters an account number using the keypad.
- The entered account number is checked against the account number defined in the source.
- The user then enters the PIN.
- The PIN is displayed as asterisks on the LCD while entering it.
- Three invalid PIN attempts cause the system to display a warning and activate the buzzer output.

**Demo credentials defined in the source code:**

| Parameter | Value |
|---|---:|
| Account number | `1111` |
| Initial PIN | `3333` |

These are demonstration values defined in `atm_run.c`, not secure banking credentials.

### 2. Main Menu

After successful login, the LCD displays the following operations:

| Key | Operation |
|---|---|
| 1 | Balance enquiry |
| 2 | Cash withdrawal |
| 3 | Cash deposit |
| 4 | Change PIN |
| 5 | Display transaction history |
| 6 | Exit / logout |

### 3. Balance Enquiry

- Displays the current RTC date and time.
- Displays the available account balance on the LCD.
- Transmits the account number, date, time and balance information through UART0.

### 4. Cash Withdrawal

- Prompts the user to enter an amount.
- Accepts non-zero amounts in multiples of 100.
- Checks whether the entered amount is within the available balance.
- Deducts the amount when sufficient balance is available.
- Displays a success or insufficient-balance message.
- Adds a successful withdrawal to transaction history and sends its details through UART0.

### 5. Cash Deposit

- Prompts the user to enter an amount.
- Accepts non-zero amounts in multiples of 100.
- Adds the entered amount to the current balance.
- Displays a deposit-success message.
- Adds the deposit to transaction history and sends its details through UART0.

### 6. PIN Change

- Requests the existing PIN.
- Verifies the entered PIN.
- Requests a new PIN after successful verification.
- Updates the PIN in the running program.

**Note:** The PIN is stored in a RAM variable. It is not saved to non-volatile memory, so the changed PIN does not persist after a reset or power cycle.

### 7. Transaction History

The system records successful deposits and withdrawals with:

- Account number
- Transaction type
- Transaction amount
- Date
- Time

The history is maintained in an array with a maximum capacity of 10 records. When the array is full, the oldest record is removed to make room for a new record.

The transaction history is stored in RAM and is cleared when the system restarts.

## System Block Diagram

![System Block Diagram](ATM_System_Block_Diagram.png)
## Hardware Requirements

| Component | Function |
|---|---|
| ARM7 LPC21xx development board | Main controller |
| 16×2 LCD | Displays menus and messages |
| 4×4 matrix keypad | User input and menu selection |
| Buzzer | Warning indication for invalid PIN attempts and insufficient balance |
| External switch/input | Generates EINT1 interrupt for RTC configuration |
| USB-to-UART interface | Connects the controller to a computer |
| Power supply and connecting wires | Circuit power and peripheral connections |

Confirm the exact controller model and physical board connections before assembling the circuit. The source files include the `LPC21xx.h` device header.

## Pin Configuration

The following assignments are taken from the supplied source-code definitions.

### LCD Connections

| LCD Signal | Microcontroller Pin |
|---|---|
| Data lines D0–D7 | P0.8–P0.15 |
| RS | P0.16 |
| EN | P0.17 |
| RW | P0.18 |

The LCD is initialized in 8-bit, two-line mode.

### Keypad Connections

| Keypad Signal | Microcontroller Pin |
|---|---|
| Row 0 | P1.16 |
| Row 1 | P1.17 |
| Row 2 | P1.18 |
| Row 3 | P1.19 |
| Column 0 | P1.20 |
| Column 1 | P1.21 |
| Column 2 | P1.22 |
| Column 3 | P1.23 |

### Other Peripheral Connections

| Peripheral | Pin / Configuration | Function |
|---|---|---|
| UART0 TXD | P0.0 | Serial transmission |
| UART0 RXD | P0.1 | Serial reception pin configuration |
| Buzzer | P0.2 | Warning output |
| EINT1 | P0.3 | External interrupt input |
| RTC | Internal RTC registers | Date and time management |

**Important:** Check the board schematic and electrical requirements before connecting the LCD, buzzer or UART interface. Do not connect RS-232 voltage levels directly to microcontroller pins.

## Software Requirements

| Tool / Technology | Purpose |
|---|---|
| Embedded C | Firmware development |
| Keil µVision or compatible ARM toolchain | Source-code editing and compilation |
| LPC21xx device support | Microcontroller register definitions |
| Flash Magic or compatible ISP tool | Programming the target board |
| Serial terminal | Viewing UART0 output |
| USB-UART interface | Serial connection to a computer |

The supplied archive contains C source and header files. A complete IDE project configuration and startup files are not included.

## Firmware Architecture

The firmware is organized into separate modules. Each module handles a particular peripheral or ATM operation.

| File | Responsibility |
|---|---|
| `main.c` | Initializes peripherals and starts the ATM application |
| `atm_run.c / atm_run.h` | Login, main menu, PIN change and application flow |
| `transaction.c / transaction.h` | Balance enquiry, withdrawal and deposit |
| `transaction_history.c / Transaction_history.h` | Stores and displays transaction history |
| `rtc.c / rtc.h` | RTC initialization, date/time display and configuration |
| `lcd.c / lcd.h` | LCD initialization and display functions |
| `lcd_defines.h` | LCD commands and pin definitions |
| `kpm.c / kpm.h` | Keypad scanning and numeric input |
| `kpm_defines.h` | Keypad row and column pin definitions |
| `uart.c / uart.h` | UART0 initialization and serial transmission |
| `uart_defines.h` | UART baud rate and register configuration |
| `interrupt.c / interrupt.h` | EINT1 interrupt configuration and service routine |
| `delay.c / delay.h` | Microsecond, millisecond and second delays |
| `defines.h` | Bit manipulation and GPIO helper macros |
| `types.h` | User-defined data types |

## Project Workflow

1. Initialize the keypad, LCD, RTC, EINT1 and UART0.
2. Display the ATM initialization message through UART0.
3. Display the welcome screen and current RTC information.
4. Check whether an external interrupt requests RTC configuration.
5. Ask the user to enter the account number.
6. Verify the account number and request the PIN.
7. Verify the PIN and allow access to the main menu.
8. Execute the selected ATM operation.
9. Update the balance for successful deposits and withdrawals.
10. Record successful deposit and withdrawal transactions with RTC date and time.
11. Transmit transaction details through UART0.
12. Allow the user to change the PIN or view transaction history.
13. Log out when the exit option is selected.

## Module Description

### LCD Module

The LCD driver provides functions for:

- LCD initialization.
- Sending commands.
- Displaying individual characters.
- Displaying strings.
- Displaying integer and floating-point values.

### Keypad Module

The keypad driver scans four rows and four columns to identify the pressed key.

The numeric input functions support:

| Key | Operation |
|---|---|
| `0–9` | Enter numeric values |
| `*` | Delete the last entered digit |
| `#` | Confirm the entered value |
| `A–D` | Available keypad keys; application actions depend on the menu logic |

### RTC Module

The internal RTC provides:

- Seconds
- Minutes
- Hours
- Date
- Month
- Year

The user can configure date and time through the keypad menu. The displayed date and time are used when generating transaction information.

### UART Module

UART0 is configured with a baud rate of 9600.

The firmware transmits:

- ATM initialization messages.
- Login success information.
- Balance enquiry details.
- Deposit and withdrawal details.
- Transaction history.
- Logout information.

### External Interrupt Module

EINT1 is configured as an edge-triggered external interrupt.

When the interrupt occurs, the interrupt service routine sets a flag. The application checks this flag and opens the RTC date/time configuration menu.

## Repository Structure

```text
ATM_SIMULATOR/
│
├── main.c
├── atm_run.c
├── atm_run.h
│
├── transaction.c
├── transaction.h
│
├── transaction_history.c
├── Transaction_history.h
│
├── rtc.c
├── rtc.h
│
├── lcd.c
├── lcd.h
├── lcd_defines.h
│
├── kpm.c
├── kpm.h
├── kpm_defines.h
│
├── uart.c
├── uart.h
├── uart_defines.h
│
├── interrupt.c
├── interrupt.h
│
├── delay.c
├── delay.h
│
├── defines.h
└── types.h
```

## Build and Execution

1. Open Keil µVision or a compatible ARM development environment.
2. Create or open a project for the exact LPC21xx target device used by your board.
3. Add all supplied `.c` source files to the project.
4. Add the required device startup file and configure the target device.
5. Configure the include paths for the supplied header files and device support.
6. Verify the oscillator and peripheral clock settings.
7. Build the project and resolve any compilation errors.
8. Generate the HEX file if required by the programming tool.
9. Connect the peripherals according to the pin configuration and board schematic.
10. Program the microcontroller using Flash Magic or a compatible ISP tool.
11. Connect UART0 to a serial terminal configured for **9600 baud, 8 data bits, no parity and 1 stop bit (9600 8N1)**.
12. Power on the board and test the login and ATM operations.

The exact target-device selection, startup file and clock configuration must match the physical development board.

## Testing Checklist

| Test ID | Test Condition | Expected Behaviour |
|---|---|---|
| TC01 | Power on | Peripheral initialization starts |
| TC02 | Enter correct account number | PIN entry screen is displayed |
| TC03 | Enter correct PIN | Login succeeds |
| TC04 | Enter incorrect account number | Invalid account message is displayed |
| TC05 | Enter incorrect PIN | Invalid password message is displayed |
| TC06 | Enter incorrect PIN three times | Warning is displayed and buzzer output is activated |
| TC07 | Select balance enquiry | Current balance is displayed and transmitted |
| TC08 | Withdraw an amount within the balance | Balance is reduced |
| TC09 | Withdraw an amount greater than the balance | Insufficient-balance message is displayed |
| TC10 | Deposit an amount | Balance is increased |
| TC11 | Enter an invalid transaction amount | Amount is rejected |
| TC12 | Change PIN using the correct old PIN | New PIN is accepted |
| TC13 | View transaction history | Stored transaction records are transmitted |
| TC14 | Trigger EINT1 | RTC configuration menu is requested |
| TC15 | Select logout | Logout information is transmitted |

Record actual hardware test results before marking any test as passed.

## Technical Skills Demonstrated

| Area | Concepts |
|---|---|
| Embedded C | Modular programming, functions, structures and header files |
| ARM7 / LPC21xx | Register-level programming |
| GPIO | Pin configuration and bit manipulation |
| LCD | 8-bit interfacing and display control |
| Keypad | 4×4 matrix scanning and numeric input |
| RTC | Date and time handling |
| UART | Serial communication and formatted data transmission |
| Interrupts | External interrupt handling and ISR |
| Data structures | Structure-based transaction records and arrays |
| Embedded application design | Menu-driven program flow and peripheral integration |

## Limitations

- The project uses a fixed demonstration account number and initial PIN.
- The balance and PIN are maintained in RAM and are not saved permanently.
- Transaction history is limited to 10 records and is lost after a restart.
- The implementation is a learning-oriented ATM simulation, not a real banking or payment system.
- The supplied archive does not include a complete IDE project, startup file, circuit schematic or hardware test evidence.

## Future Enhancements

- Add multiple user accounts.
- Store account details and balances in non-volatile memory.
- Save transaction history permanently using EEPROM or an SD card.
- Improve PIN security and add account-lockout handling.
- Add fund transfer between accounts.
- Add receipt generation through a serial printer.
- Improve input validation and transaction error handling.
- Develop a PC-based interface to display transaction records.

## Conclusion

The ATM Simulator demonstrates the development of a menu-driven embedded application using Embedded C and an ARM7 microcontroller. It integrates LCD interfacing, matrix keypad scanning, RTC date/time handling, UART communication and external interrupt handling.

The project provides practical experience in microcontroller programming, peripheral interfacing, modular firmware development and implementing basic banking operations in an embedded environment.

---

## Author

**Developed using Embedded C and ARM7 microcontroller technology.**
