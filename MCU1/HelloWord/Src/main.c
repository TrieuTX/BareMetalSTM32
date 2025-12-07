// Định nghĩa địa chỉ thanh ghi (dựa trên Reference Manual RM0390)
#define PERIPH_BASE        0x40000000UL
#define AHB1PERIPH_BASE    (PERIPH_BASE + 0x00020000UL)
#define RCC_BASE           (AHB1PERIPH_BASE + 0x3800UL)
#define GPIOA_BASE         (AHB1PERIPH_BASE + 0x0000UL)

// Thanh ghi RCC
#define RCC_AHB1ENR        (*(volatile unsigned int*)(RCC_BASE + 0x30))

// Thanh ghi GPIOA
#define GPIOA_MODER        (*(volatile unsigned int*)(GPIOA_BASE + 0x00))
#define GPIOA_OTYPER       (*(volatile unsigned int*)(GPIOA_BASE + 0x04))
#define GPIOA_PUPDR        (*(volatile unsigned int*)(GPIOA_BASE + 0x0C))
#define GPIOA_BSRR         (*(volatile unsigned int*)(GPIOA_BASE + 0x18))

// Delay thô
void delay(volatile unsigned int t) {
    while(t--);
}

int main(void)
{
    // 1. Bật clock GPIOA (bit 0)
    RCC_AHB1ENR |= (1 << 0);

    // 2. Cấu hình PA5 làm output
    // MODER5 = 01
    GPIOA_MODER &= ~(3 << (5 * 2));
    GPIOA_MODER |=  (1 << (5 * 2));

    // push-pull
    GPIOA_OTYPER &= ~(1 << 5);

    // no pull-up / pull-down
    GPIOA_PUPDR &= ~(3 << (5 * 2));

    while (1)
    {

    	printf("Hello SWO from STM32F446RE!\n");
        // LED ON → BSRR set bit
        GPIOA_BSRR = (1 << 5);
        delay(500000);

        // LED OFF → BSRR reset bit (bit + 16)
        GPIOA_BSRR = (1 << (5 + 16));
        delay(500000);
    }
}
