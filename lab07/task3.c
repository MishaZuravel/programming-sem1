#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#ifdef _WIN32
#include <windows.h>
#endif

typedef struct {
    uint32_t serial_number;
    float current_power;
    float tariff_coeff;
    char address[32];
    uint8_t relay_status;
} SmartMeter;

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    const char *filename = "database.bin";
    FILE *file = fopen(filename, "rb+");
    if (file == NULL) {
        perror("Помилка відкриття файлу в режимі rb+");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    if (file_size <= 0 || (size_t)file_size % sizeof(SmartMeter) != 0) {
        fprintf(stderr, "Помилка: некоректний розмір файлу бази даних.\n");
        fclose(file);
        return 1;
    }

    size_t total_records = (size_t)file_size / sizeof(SmartMeter);

    int idx_input = -1;
    printf("=== Пряма модифікація запису через fseek() (Варіант 9) ===\n");
    printf("Доступно записів у '%s': %zu (індекси від 0 до %zu)\n",
           filename, total_records, total_records - 1);
    printf("Введіть індекс запису для редагування: ");

    if (scanf("%d", &idx_input) != 1 || idx_input < 0 || (size_t)idx_input >= total_records) {
        fprintf(stderr, "Помилка: індекс виходить за межі діапазону [0..%zu].\n", total_records - 1);
        fclose(file);
        return 1;
    }

    size_t index = (size_t)idx_input;
    long offset = (long)(index * sizeof(SmartMeter));

    if (fseek(file, offset, SEEK_SET) != 0) {
        perror("Помилка позиціонування fseek");
        fclose(file);
        return 1;
    }

    SmartMeter record;
    if (fread(&record, sizeof(SmartMeter), 1, file) != 1) {
        fprintf(stderr, "Помилка зчитування запису #%zu.\n", index);
        fclose(file);
        return 1;
    }

    printf("\nПоточні дані запису #%zu (байтове зміщення %ld Б):\n", index, offset);
    printf("  Серійний номер: %u\n", record.serial_number);
    printf("  Адреса будинку: %s\n", record.address);
    printf("  Потужність:     %.2f кВт\n", record.current_power);
    printf("  Тариф:          %.2f\n", record.tariff_coeff);
    printf("  Статус реле:    %u (%s)\n\n", record.relay_status, record.relay_status ? "ON" : "OFF");

    float new_power = 0.0f;
    int new_relay = 0;
    printf("Введіть нову поточну потужність (кВт): ");
    if (scanf("%f", &new_power) != 1 || new_power < 0.0f) {
        fprintf(stderr, "Помилка: некоректне значення потужності.\n");
        fclose(file);
        return 1;
    }

    printf("Введіть новий статус реле (1 - ON, 0 - OFF): ");
    if (scanf("%d", &new_relay) != 1 || (new_relay != 0 && new_relay != 1)) {
        fprintf(stderr, "Помилка: статус реле має бути 0 або 1.\n");
        fclose(file);
        return 1;
    }

    record.current_power = new_power;
    record.relay_status = (uint8_t)new_relay;

    if (fseek(file, offset, SEEK_SET) != 0) {
        perror("Помилка повторного позиціонування fseek");
        fclose(file);
        return 1;
    }

    if (fwrite(&record, sizeof(SmartMeter), 1, file) != 1) {
        fprintf(stderr, "Помилка запису оновленої структури на диск.\n");
        fclose(file);
        return 1;
    }

    fclose(file);
    printf("\nЗапис #%zu успішно оновлено безпосередньо на диску (зміщення %ld Б).\n", index, offset);

    return 0;
}
