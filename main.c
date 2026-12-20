#include <stdint.h>

// Base addresses for STM32F411
#define RCC_BASE        0x40023800UL
#define GPIOA_BASE      0x40020000UL
#define USART2_BASE     0x40004400UL

// RCC registers
#define RCC_AHB1ENR     (*(volatile uint32_t *)(RCC_BASE + 0x30))
#define RCC_APB1ENR     (*(volatile uint32_t *)(RCC_BASE + 0x40))

// GPIOA registers (PA2 = USART2_TX, PA3 = USART2_RX on AF7)
#define GPIOA_MODER     (*(volatile uint32_t *)(GPIOA_BASE + 0x00))
#define GPIOA_AFRL      (*(volatile uint32_t *)(GPIOA_BASE + 0x20)) // Pins 0..7

// USART2 registers (on APB1 bus)
#define USART2_SR       (*(volatile uint32_t *)(USART2_BASE + 0x00)) // Status Register
#define USART2_DR       (*(volatile uint32_t *)(USART2_BASE + 0x04)) // Data Register
#define USART2_BRR      (*(volatile uint32_t *)(USART2_BASE + 0x08)) // Baud Rate Register
#define USART2_CR1      (*(volatile uint32_t *)(USART2_BASE + 0x0C)) // Control Register 1

static void delay(volatile uint32_t count) {
    while (count--) {
        __asm__("nop");
    }
}

static void uart2_init(void) {
    // 1. Enable clocks for GPIOA (AHB1 bit 0) and USART2 (APB1 bit 17)
    RCC_AHB1ENR |= (1U << 0);
    RCC_APB1ENR |= (1U << 17);

    // 2. Configure PA2 (TX) as Alternate Function mode (Bits 5:4 = 10)
    GPIOA_MODER &= ~(3U << (2 * 2));
    GPIOA_MODER |=  (2U << (2 * 2));

    // 3. Select AF7 (USART2_TX) for PA2 in GPIOA_AFRL (Bits 11:8 = 0111)
    GPIOA_AFRL &= ~(0xFU << (2 * 4));
    GPIOA_AFRL |=  (7U   << (2 * 4));

    // 4. Configure Baud Rate = 115200 bps (with 16 MHz HSI clock)
    // USARTDIV = 16,000,000 / (16 * 115200) = 8.6805
    // Mantissa = 8 (0x8), Fraction = round(0.6805 * 16) = 11 (0xB)
    USART2_BRR = (8U << 4) | 11U;

    // 5. Enable Transmitter (TE = Bit 3) and USART2 (UE = Bit 13)
    USART2_CR1 = (1U << 3) | (1U << 13);
}

static void uart2_write_char(char c) {
    // Wait until Transmit Data Register Empty (TXE = Bit 7 in USART2_SR)
    while (!(USART2_SR & (1U << 7))) {
    }
    USART2_DR = (uint8_t)c;
}

static void uart2_write_string(const char *str) {
    while (*str) {
        uart2_write_char(*str++);
    }
}

int main(void) {
    uart2_init();

    for (;;) {
        uart2_write_string("Hello from bare-metal STM32F411!\r\n");
        delay(1500000);
    }
}
