#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#ifdef _WIN32
#include <windows.h>
#endif

/* Поля впорядковано за спаданням розміру/вирівнювання (без покажчиків) */
typedef struct {
    uint32_t serial_number;   /* 4 байти (вирівнювання 4) */
    float current_power;      /* 4 байти (вирівнювання 4) */
    float tariff_coeff;       /* 4 байти (вирівнювання 4) */
    char address[32];         /* 32 байти (вирівнювання 1) */
    uint8_t relay_status;     /* 1 байт  (вирівнювання 1, +3 байти padding) */
} SmartMeter;

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    printf("=== Бінарна серіалізація бази розумних лічильників (Варіант 9) ===\n");
    printf("Фізичний розмір структури SmartMeter: %zu байтів\n\n", sizeof(SmartMeter));

    SmartMeter meters[] = {
        {100451, 3.45f, 1.00f, "вул. Київська, 10", 1},
        {100452, 6.80f, 1.25f, "вул. Перемоги, 24", 1},
        {100453, 1.90f, 0.85f, "пр. Миру, 5, кв. 8", 1},
        {100454, 8.20f, 1.50f, "вул. Соборна, 41", 1},
        {100455, 0.00f, 1.00f, "вул. Польова, 7", 0},
        {100456, 5.60f, 1.25f, "вул. Садова, 19", 1}
    };

    size_t count = sizeof(meters) / sizeof(meters[0]);
    const char *filename = "database.bin";

    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        perror("Помилка відкриття файлу для бінарного запису");
        return 1;
    }

    size_t written = fwrite(meters, sizeof(SmartMeter), count, file);
    if (written != count) {
        fprintf(stderr, "Помилка запису: записано %zu із %zu записів.\n", written, count);
        fclose(file);
        return 1;
    }

    if (fclose(file) != 0) {
        perror("Помилка закриття файлу");
        return 1;
    }

    printf("Успішно серіалізовано %zu записів (%zu байтів) у файл '%s'.\n",
           written, written * sizeof(SmartMeter), filename);

    return 0;
}