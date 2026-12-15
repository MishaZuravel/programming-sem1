#include <stdio.h>
#include <stdint.h>

#ifdef _WIN32
#include <windows.h>
#endif

/* Прототипи функцій */
uint32_t set_bit(uint32_t reg, uint8_t bit);
uint32_t clear_bit(uint32_t reg, uint8_t bit);
uint32_t toggle_bit(uint32_t reg, uint8_t bit);
int check_bit(uint32_t reg, uint8_t bit);
void print_binary(uint32_t reg);

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif

    /* Початковий стан: встановлено сусідні біти (3, 4, 5, 7, 9, 11, 12, 14)
       для перевірки, що зміна цільових бітів не порушує сусідні розряди */
    uint32_t gpio_reg = (1U << 3) | (1U << 4) | (1U << 5) | (1U << 7) |
                        (1U << 9) | (1U << 11) | (1U << 12) | (1U << 14);

    printf("=== Емуляція 32-бітного регістра GPIO (Варіант 9) ===\n\n");
    printf("Початковий стан регістра (0x%08X):\n", gpio_reg);
    print_binary(gpio_reg);

    /* 1. Встановити біт 10 */
    gpio_reg = set_bit(gpio_reg, 10);
    printf("\n1. Після set_bit(reg, 10) [встановлено біт 10] (0x%08X):\n", gpio_reg);
    print_binary(gpio_reg);

    /* 2. Скинути біт 4 */
    gpio_reg = clear_bit(gpio_reg, 4);
    printf("\n2. Після clear_bit(reg, 4) [скинуто біт 4] (0x%08X):\n", gpio_reg);
    print_binary(gpio_reg);

    /* 3. Інвертувати біт 13 (перший раз: 0 -> 1) */
    gpio_reg = toggle_bit(gpio_reg, 13);
    printf("\n3а. Після toggle_bit(reg, 13) [інверсія 0 -> 1] (0x%08X):\n", gpio_reg);
    print_binary(gpio_reg);

    /* Інвертувати біт 13 (другий раз: 1 -> 0) */
    gpio_reg = toggle_bit(gpio_reg, 13);
    printf("\n3б. Після повторного toggle_bit(reg, 13) [інверсія 1 -> 0] (0x%08X):\n", gpio_reg);
    print_binary(gpio_reg);

    /* 4. Перевірити стан біта 7 */
    int state_bit7 = check_bit(gpio_reg, 7);
    printf("\n4. Перевірка стану біта №7 через check_bit(reg, 7): %d\n", state_bit7);

    return 0;
}

uint32_t set_bit(uint32_t reg, uint8_t bit) {
    if (bit >= 32) return reg;
    return reg | (1U << bit);
}

uint32_t clear_bit(uint32_t reg, uint8_t bit) {
    if (bit >= 32) return reg;
    return reg & ~(1U << bit);
}

uint32_t toggle_bit(uint32_t reg, uint8_t bit) {
    if (bit >= 32) return reg;
    return reg ^ (1U << bit);
}

int check_bit(uint32_t reg, uint8_t bit) {
    if (bit >= 32) return 0;
    return (reg & (1U << bit)) ? 1 : 0;
}

void print_binary(uint32_t reg) {
    printf("   BIN: ");
    for (int i = 31; i >= 0; i--) {
        printf("%c", ((reg >> i) & 1U) ? '1' : '0');
        if (i > 0 && i % 4 == 0) {
            printf(" ");
        }
    }
    printf("\n");
}