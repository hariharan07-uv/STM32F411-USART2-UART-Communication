# STM32F411 – USART2 UART Serial Communication

## Overview

This project demonstrates bare-metal UART serial communication on the **STM32F411 (ARM Cortex-M4)** using direct memory-mapped register access without STM32 HAL or LL libraries.

The project uses **USART2** to transmit serial messages through GPIO pins PA2 (TX) and PA3 (RX) using Alternate Function 7 (AF7).

The USART2 peripheral is configured with a baud rate of 115200 bps, allowing the STM32 microcontroller to transmit messages to a serial terminal.

## Features

- Bare-metal STM32 programming.
- Direct peripheral register access.
- RCC peripheral clock configuration.
- GPIO Alternate Function configuration.
- USART2 peripheral initialization.
- UART baud rate configuration.
- Serial data transmission.
- Transmit Data Register Empty (TXE) flag polling.
- Character and string transmission.
- No STM32 HAL or LL libraries.

## Hardware Requirements

| Component | Description |
|---|---|
| Microcontroller | STM32F411 |
| Architecture | ARM Cortex-M4 |
| Communication Peripheral | USART2 |
| TX Pin | PA2 |
| RX Pin | PA3 |
| Alternate Function | AF7 |
| Baud Rate | 115200 bps |
| Data Bits | 8 |
| Parity | None |
| Stop Bits | 1 |
| Debugger | ST-LINK |
| Clock Source | HSI (16 MHz assumed) |

## Working Principle

1. Enable GPIOA and USART2 peripheral clocks.
2. Configure PA2 as Alternate Function mode.
3. Select AF7 for USART2_TX.
4. Configure the USART2 baud rate to 115200 bps.
5. Enable the USART transmitter (TE).
6. Enable the USART2 peripheral (UE).
7. Check the TXE flag before transmitting each character.
8. Write the character into the USART2 Data Register.
9. Transmit the complete string through USART2.
10. Repeat the transmission with a software delay.

## USART2 Configuration

Assuming the USART2 peripheral clock is 16 MHz:

**Baud Rate:**

$$
Baud\ Rate = 115200\ bps
$$

**USARTDIV Calculation:**

$$
USARTDIV = \frac{16,000,000}{16 \times 115200}
$$

$$
USARTDIV = 8.6805
$$

**Mantissa:**

$$
Mantissa = 8
$$

**Fraction:**

$$
Fraction = round(0.6805 \times 16)
$$

$$
Fraction = 11
$$

**Baud Rate Register (BRR):**

$$
BRR = (8 \times 16) + 11
$$

$$
BRR = 139
$$

$$
\boxed{BRR = 0x008B}
$$
## UART Communication Parameters

| Parameter | Configuration |
|---|---|
| Baud Rate | 115200 |
| Data Bits | 8 |
| Parity | None |
| Stop Bits | 1 |
| Transmission Mode | Asynchronous |
| Peripheral | USART2 |

## Register Configuration

| Register | Purpose |
|---|---|
| RCC_AHB1ENR | Enable GPIOA clock |
| RCC_APB1ENR | Enable USART2 clock |
| GPIOA_MODER | Configure PA2 Alternate Function |
| GPIOA_AFRL | Select AF7 for USART2_TX |
| USART2_BRR | Configure baud rate |
| USART2_CR1 | Enable USART and transmitter |
| USART2_SR | Check transmission status |
| USART2_DR | Transmit serial data |

## Transmitted Output

The STM32 continuously transmits the following message through USART2:

```text
Hello from bare-metal STM32F411!
Hello from bare-metal STM32F411!
Hello from bare-metal STM32F411!
```

The output can be observed using a serial terminal such as PuTTY, Tera Term, or GTKTerm.

## Important Concepts Learned

- Understanding UART and USART communication.
- Configuring GPIO Alternate Functions.
- Understanding STM32 peripheral clock configuration.
- Calculating UART baud rates.
- Understanding USART Baud Rate Register (BRR).
- Transmitting data using the USART Data Register.
- Understanding TXE status flag polling.
- Implementing character and string transmission.
- Working with asynchronous serial communication.

## Code Structure

```text
STM32F411-USART2-UART-Communication/
│
├── Core/
│   └── Src/
│       └── main.c
│
├── startup/
│   └── startup_stm32f411vetx.s
│
└── README.md
```
## Output
<img width="1600" height="900" alt="image" src="https://github.com/user-attachments/assets/1cfc3abb-ad37-41ee-8168-1b0b65dededc" />


## Learning Outcome

This project helped me understand how UART serial communication works at the hardware register level, including GPIO Alternate Function configuration, baud rate generation, USART initialization, and serial data transmission.

**Next Step:** Explore UART reception, full-duplex communication, interrupt-driven UART, and DMA-based serial communication.

---

**Platform:** STM32F411  
**Programming Language:** Embedded C  
**Programming Approach:** Bare-Metal Register-Level Programming  
**Communication Protocol:** UART / USART2
