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
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Помилка відкриття бінарного файлу для читання");
        return 1;
    }

    /* Визначення точного розміру файлу через fseek() та ftell() */
    if (fseek(file, 0, SEEK_END) != 0) {
        perror("Помилка позиціонування курсора fseek");
        fclose(file);
        return 1;
    }

    long file_size = ftell(file);
    if (file_size <= 0) {
        fprintf(stderr, "Помилка: файл порожній або не вдалося визначити розмір.\n");
        fclose(file);
        return 1;
    }

    if ((size_t)file_size % sizeof(SmartMeter) != 0) {
        fprintf(stderr, "Помилка цілісності: розмір файлу (%ld Б) не кратний sizeof(SmartMeter) (%zu Б).\n",
                file_size, sizeof(SmartMeter));
        fclose(file);
        return 1;
    }

    size_t count = (size_t)file_size / sizeof(SmartMeter);

    /* Динамічне виділення пам'яті в купі під знайдену кількість записів */
    SmartMeter *meters = (SmartMeter *)malloc(count * sizeof(SmartMeter));
    if (meters == NULL) {
        fprintf(stderr, "Критична помилка: дефіцит оперативної пам'яті (malloc повернув NULL).\n");
        fclose(file);
        return 1;
    }

    /* Повернення курсора на початок файлу та пакетне зчитування */
    rewind(file);
    size_t read_count = fread(meters, sizeof(SmartMeter), count, file);
    fclose(file);

    if (read_count != count) {
        fprintf(stderr, "Помилка читання: прочитано %zu із %zu записів.\n", read_count, count);
        free(meters);
        meters = NULL;
        return 1;
    }

    printf("=== Аналіз бази розумних лічильників (Варіант 9) ===\n");
    printf("Розмір файлу '%s': %ld байтів | Кількість записів: %zu\n\n",
           filename, file_size, count);

    printf("+-------+----------+------------+-------+--------+--------------------------+\n");
    printf("| Інд.  | Серійний | Потужн.,кВт| Тариф | Реле   | Адреса будинку           |\n");
    printf("+-------+----------+------------+-------+--------+--------------------------+\n");

    float total_district_power = 0.0f;
    size_t high_load_count = 0;

    for (size_t i = 0; i < count; i++) {
        total_district_power += meters[i].current_power;
        printf("| %-5zu | %-8u | %10.2f | %5.2f | %-6s | %s\n",
               i,
               meters[i].serial_number,
               meters[i].current_power,
               meters[i].tariff_coeff,
               meters[i].relay_status ? "ON" : "OFF",
               meters[i].address);
    }
    printf("+-------+----------+------------+-------+--------+--------------------------+\n");

    /* Фільтрація споживачів із потужністю понад 5.0 кВт */
    printf("\n--- Споживачі з поточною потужністю понад 5.0 кВт ---\n");
    for (size_t i = 0; i < count; i++) {
        if (meters[i].current_power > 5.0f) {
            printf("  [!] Лічильник #%u (%s): %.2f кВт (тариф %.2f)\n",
                   meters[i].serial_number,
                   meters[i].address,
                   meters[i].current_power,
                   meters[i].tariff_coeff);
            high_load_count++;
        }
    }

    if (high_load_count == 0) {
        printf("  Споживачів із навантаженням > 5.0 кВт не виявлено.\n");
    }

    printf("\nЗагальна кількість об'єктів > 5.0 кВт: %zu\n", high_load_count);
    printf("Сумарне енергоспоживання району: %.2f кВт\n", total_district_power);

    /* Звільнення динамічної пам'яті та занулення покажчика */
    free(meters);
    meters = NULL;

    return 0;
}
