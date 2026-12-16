#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define PACKET_SIZE 64

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    int m_input = 0;
    printf("=== Динамічний буфер Ethernet-пакетів M x 64 байтів (Варіант 9) ===\n");
    printf("Введіть кількість пакетів у черзі M: ");
    if (scanf("%d", &m_input) != 1 || m_input <= 0) {
        fprintf(stderr, "Помилка: кількість пакетів M має бути додатним числом.\n");
        return 1;
    }

    size_t m = (size_t)m_input;

    /* Виділення масиву покажчиків на M мережевих пакетів */
    uint8_t **packets = (uint8_t **)malloc(m * sizeof(uint8_t *));
    if (packets == NULL) {
        fprintf(stderr, "Помилка виділення пам'яті під таблицю покажчиків.\n");
        return 1;
    }

    /* Виділення 64 байтів у купі під кожен Ethernet-фрейм */
    for (size_t i = 0; i < m; i++) {
        packets[i] = (uint8_t *)calloc(PACKET_SIZE, sizeof(uint8_t));
        if (packets[i] == NULL) {
            fprintf(stderr, "Помилка виділення пам'яті для пакета #%zu.\n", i);
            for (size_t j = 0; j < i; j++) {
                free(packets[j]);
                packets[j] = NULL;
            }
            free(packets);
            packets = NULL;
            return 1;
        }

        /* Імітація заголовка Ethernet (Dst MAC, Src MAC, EtherType 0x0800) та навантаження */
        packets[i][0] = 0xAA; packets[i][1] = 0xBB; packets[i][2] = 0xCC;
        packets[i][3] = 0x00; packets[i][4] = 0x11; packets[i][5] = (uint8_t)(i + 1);
        packets[i][12] = 0x08; packets[i][13] = 0x00;
        packets[i][14] = (uint8_t)(100 + i);
    }

    printf("\nСформовано %zu Ethernet-пакетів по %d байтів (загалом %zu байтів у купі):\n",
           m, PACKET_SIZE, m * PACKET_SIZE);
    for (size_t i = 0; i < m; i++) {
        printf("  Пакет #%zu [addr %p]: DstMAC=%02X:%02X:%02X:%02X:%02X:%02X | Type=0x%02X%02X | Payload[0]=%u\n",
               i, (void *)packets[i],
               packets[i][0], packets[i][1], packets[i][2],
               packets[i][3], packets[i][4], packets[i][5],
               packets[i][12], packets[i][13], packets[i][14]);
    }

    /* Повне звільнення двовимірної структури в купі та занулення покажчиків */
    for (size_t i = 0; i < m; i++) {
        free(packets[i]);
        packets[i] = NULL;
    }
    free(packets);
    packets = NULL;

    printf("\nУсі динамічні блоки успішно звільнено.\n");
    return 0;
}
