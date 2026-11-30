# STM32 Communication Protocols – I2C, SPI and UART

## Project Overview

This project demonstrates the implementation, configuration, testing and simulation of three commonly used serial communication protocols using STM32 microcontrollers.

The project focuses on understanding how STM32 boards communicate with peripheral devices and other microcontrollers through:

- **I2C (Inter-Integrated Circuit)**
- **SPI (Serial Peripheral Interface)**
- **UART (Universal Asynchronous Receiver-Transmitter)**

Each communication protocol is implemented using STM32CubeIDE and evaluated through circuit simulations and output verification.

---

## Objectives

- To understand the working principles of I2C, SPI and UART communication.
- To configure STM32 peripherals using STM32CubeIDE.
- To implement Master–Slave communication wherever applicable.
- To develop and execute embedded C programs using STM32 HAL libraries.
- To simulate and verify communication between devices.
- To analyse communication signals and observe the corresponding outputs.

---

## Communication Protocols

### 1. I2C – Inter-Integrated Circuit

I2C is a synchronous, two-wire serial communication protocol that uses a shared data line and clock line.

**Main signals:**
- SDA – Serial Data
- SCL – Serial Clock

**Implementation:**
- I2C Master
- I2C Slave
- Data transmission and reception
- START and STOP conditions
- Acknowledgement (ACK/NACK)

### 2. SPI – Serial Peripheral Interface

SPI is a synchronous, full-duplex serial communication protocol that allows simultaneous data transmission and reception.

**Main signals:**
- MOSI – Master Out Slave In
- MISO – Master In Slave Out
- SCK – Serial Clock
- CS/SS – Chip Select

**Implementation:**
- SPI Master
- SPI Slave
- Serial data transmission and reception
- Clock synchronisation
- Chip selection

### 3. UART – Universal Asynchronous Receiver-Transmitter

UART is an asynchronous serial communication protocol that transfers data using separate transmit and receive lines.

**Main signals:**
- TX – Transmit
- RX – Receive

**Implementation:**
- UART configuration
- Serial data transmission
- Serial data reception
- Baud-rate configuration
- Start and Stop bit analysis

---

## Hardware and Software Requirements

### Hardware
- STM32 Microcontroller Board
- USB programming/debugging connection
- Computer system

### Software
- STM32CubeIDE
- STM32CubeMX configuration tools
- Proteus Design Suite (for circuit simulation)
- Embedded C / STM32 HAL Libraries

---

## Project Structure

```text
COMMUNICATION-PROTOCOLS-IN-STM32-BOARD/
│
└── ELEVIUM SUBMISSION/
    │
    ├── STM32CubeIDE Files/
    │   ├── I2C Master/
    │   ├── I2C Slave/
    │   ├── SPI Master/
    │   ├── SPI Slave/
    │   └── UART/
    │
    ├── Circuit Diagrams/
    │
    ├── Output/
    │   ├── I2C/
    │   ├── SPI/
    │   └── UART/
    │
    └── Reports/
```

*The structure above represents the intended organisation; folder names may vary according to the submitted files.*

---

## Implementation and Testing

The communication protocols are configured using STM32CubeIDE. Peripheral settings and GPIO configurations are generated through the STM32 configuration tools.

Embedded C programs are developed using the STM32 HAL libraries.

The implementations are tested through circuit simulation and output verification. Communication signals are analysed to understand the operation of each protocol.

---

## Results

The project demonstrates the fundamental operation of the three serial communication protocols:

- **I2C:** Demonstrates communication using SDA and SCL with address-based device selection and acknowledgement.
- **SPI:** Demonstrates synchronous data exchange using MOSI, MISO, SCK and chip select.
- **UART:** Demonstrates asynchronous serial data transmission and reception using TX and RX.

Circuit diagrams, program files, simulation outputs and reports are included in the repository.

---

## Learning Outcomes

- Understanding serial communication protocols.
- STM32 peripheral configuration and programming.
- Embedded C programming using HAL libraries.
- Master–Slave communication concepts.
- Circuit simulation and debugging.
- Analysis of serial communication signals.

---

## Author

**GitHub:** [vishwashm](https://github.com/vishwashm)

## Repository

[COMMUNICATION-PROTOCOLS-IN-STM32-BOARD](https://github.com/vishwashm/COMMUNICATION-PROTOCOLS-IN-STM32-BOARD)

---

*This repository is maintained for academic and educational purposes.*
