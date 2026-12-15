#include <stdio.h>
#include <stdint.h>

#ifdef _WIN32
#include <windows.h>
#endif

/* Прототипи функцій керування апаратним регістром (Варіант 9) */
void configure_register(uint32_t *reg);
int check_status_flag(const uint32_t *reg, uint8_t bit_pos);
void print_register_state(const char *label, const uint32_t *reg);

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif

    /* Початковий стан регістра: встановлено біт 5 (блокування, який треба скинути),
       біт 7 (статусний прапорець) та сусідні контрольні біти 4, 6, 11, 13, 17, 19 */
    uint32_t peripheral_reg = (1U << 4) | (1U << 5) | (1U << 6) | (1U << 7) |
                              (1U << 11) | (1U << 13) | (1U << 17) | (1U << 19);

    printf("=== Керування 32-бітним регістром через покажчик (Варіант 9) ===\n\n");
    print_register_state("Початковий стан регістра", &peripheral_reg);

    /* Перевірка захисту від NULL */
    configure_register(NULL);

    /* Перший виклик конфігурації (біт 12 -> 1, біт 5 -> 0, біт 18: 0 -> 1) */
    configure_register(&peripheral_reg);
    print_register_state("\nПісля 1-го виклику configure_register(&reg)", &peripheral_reg);

    /* Повторний виклик конфігурації (біт 18 інвертується назад: 1 -> 0) */
    configure_register(&peripheral_reg);
    print_register_state("\nПісля 2-го виклику configure_register(&reg)", &peripheral_reg);

    /* Перевірка статусного біта №7 через захищений const-покажчик */
    int flag7 = check_status_flag(&peripheral_reg, 7);
    printf("\nСтан статусного біта №7 (check_status_flag): %d\n", flag7);

    return 0;
}

/* Модифікація регістра «на місці» за адресою:
   1) Встановити біт 12 у 1 (OR)
   2) Скинути біт 5 у 0 (AND з інверсією)
   3) Інвертувати біт 18 (XOR) */
void configure_register(uint32_t *reg) {
    if (reg == NULL) {
        return;
    }

    *reg |= (1U << 12);
    *reg &= ~(1U << 5);
    *reg ^= (1U << 18);
}

/* Перевірка стану окремого біта через захищений const-покажчик */
int check_status_flag(const uint32_t *reg, uint8_t bit_pos) {
    if (reg == NULL || bit_pos >= 32U) {
        return 0;
    }
    return ((*reg >> bit_pos) & 1U) ? 1 : 0;
}

void print_register_state(const char *label, const uint32_t *reg) {
    if (reg == NULL) {
        return;
    }
    printf("%s (HEX: 0x%08X):\n   BIN: ", label, *reg);
    for (int i = 31; i >= 0; i--) {
        printf("%c", ((*reg >> i) & 1U) ? '1' : '0');
        if (i > 0 && i % 4 == 0) {
            printf(" ");
        }
    }
    printf("\n");
}
