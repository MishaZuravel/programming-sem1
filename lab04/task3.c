#include <stdio.h>
#include <stdint.h>

#ifdef _WIN32
#include <windows.h>
#endif

/* Прототипи функцій */
uint16_t pack_telemetry(uint16_t distance, uint8_t obstacle_type, uint8_t emergency_stop);
void unpack_telemetry(uint16_t packet, uint16_t *distance, uint8_t *obstacle_type, uint8_t *emergency_stop);
void print_binary16(uint16_t word);

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    unsigned int dist_in = 0, type_in = 0, stop_in = 0;

    printf("=== Пакування пакета телеметрії (Варіант 9) ===\n");
    printf("Введіть дистанцію до перешкоди (0..1023): ");
    if (scanf("%u", &dist_in) != 1 || dist_in > 1023U) {
        fprintf(stderr, "Помилка: дистанція має бути в межах 0..1023.\n");
        return 1;
    }

    printf("Введіть тип перешкоди (0..15): ");
    if (scanf("%u", &type_in) != 1 || type_in > 15U) {
        fprintf(stderr, "Помилка: тип перешкоди має бути в межах 0..15.\n");
        return 1;
    }

    printf("Введіть прапорець екстреної зупинки (0 або 1): ");
    if (scanf("%u", &stop_in) != 1 || stop_in > 1U) {
        fprintf(stderr, "Помилка: екстрена зупинка приймає лише 0 або 1.\n");
        return 1;
    }

    printf("\n--- Початкові параметри ---\n");
    printf("Дистанція до перешкоди : %u\n", dist_in);
    printf("Тип перешкоди          : %u\n", type_in);
    printf("Екстрена зупинка       : %u\n", stop_in);

    /* Пакування у 16-бітне слово */
    uint16_t packet = pack_telemetry((uint16_t)dist_in, (uint8_t)type_in, (uint8_t)stop_in);

    printf("\n--- Сформований пакет телеметрії ---\n");
    printf("HEX: 0x%04X\n", packet);
    printf("BIN: ");
    print_binary16(packet);

    /* Зворотне розпакування */
    uint16_t dist_out = 0;
    uint8_t type_out = 0, stop_out = 0;
    unpack_telemetry(packet, &dist_out, &type_out, &stop_out);

    printf("\n--- Відновлені після розпакування параметри ---\n");
    printf("Дистанція до перешкоди : %u\n", dist_out);
    printf("Тип перешкоди          : %u\n", type_out);
    printf("Екстрена зупинка       : %u\n", stop_out);

    if (dist_in == dist_out && type_in == type_out && stop_in == stop_out) {
        printf("\nСтатус: Повна ідентичність даних підтверджена!\n");
    }

    return 0;
}

/* [Біти 0..9] distance (маска 0x03FF)
   [Біти 10..13] obstacle_type (маска 0x0F << 10)
   [Біт 14] emergency_stop (маска 0x01 << 14) */
uint16_t pack_telemetry(uint16_t distance, uint8_t obstacle_type, uint8_t emergency_stop) {
    uint16_t word = 0;
    word |= (uint16_t)(distance & 0x03FFU);
    word |= (uint16_t)((obstacle_type & 0x0FU) << 10);
    word |= (uint16_t)((emergency_stop & 0x01U) << 14);
    return word;
}

void unpack_telemetry(uint16_t packet, uint16_t *distance, uint8_t *obstacle_type, uint8_t *emergency_stop) {
    *distance = packet & 0x03FFU;
    *obstacle_type = (uint8_t)((packet >> 10) & 0x0FU);
    *emergency_stop = (uint8_t)((packet >> 14) & 0x01U);
}

void print_binary16(uint16_t word) {
    for (int i = 15; i >= 0; i--) {
        printf("%c", ((word >> i) & 1U) ? '1' : '0');
        if (i > 0 && i % 4 == 0) {
            printf(" ");
        }
    }
    printf("\n");
}
