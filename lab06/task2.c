#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    size_t capacity = 4;
    size_t count = 0;

    int *buffer = (int *)malloc(capacity * sizeof(int));
    if (buffer == NULL) {
        fprintf(stderr, "Критична помилка: не вдалося виділити початковий буфер.\n");
        return 1;
    }

    printf("=== Потоковий буфер із динамічним подвоєнням realloc() (Варіант 9) ===\n");
    printf("Початкова місткість буфера: %zu елементів.\n", capacity);
    printf("Вводьте цілі числа по одному (для зупинки введіть два однакових числа поспіль):\n");

    int value = 0;
    int prev_value = 0;
    int has_prev = 0;

    while (1) {
        printf("  [%zu] -> ", count + 1);
        if (scanf("%d", &value) != 1) {
            fprintf(stderr, "Помилка: введено нечислове значення.\n");
            free(buffer);
            buffer = NULL;
            return 1;
        }

        /* Умова зупинки для Варіанта 9: два однакових числа поспіль */
        if (has_prev && value == prev_value) {
            printf("Виявлено повторення числа (%d == %d). Введення завершено.\n", value, prev_value);
            break;
        }

        /* Перевірка переповнення та безпечне подвоєння через тимчасовий покажчик */
        if (count == capacity) {
            size_t new_capacity = capacity * 2;
            int *temp_ptr = (int *)realloc(buffer, new_capacity * sizeof(int));
            if (temp_ptr == NULL) {
                fprintf(stderr, "Помилка realloc(): дефіцит пам'яті. Звільняємо старий буфер.\n");
                free(buffer);
                buffer = NULL;
                return 1;
            }
            buffer = temp_ptr;
            capacity = new_capacity;
            printf("  [realloc] Буфер переповнено -> місткість подвоєно до %zu елементів.\n", capacity);
        }

        buffer[count++] = value;
        prev_value = value;
        has_prev = 1;
    }

    printf("\n--- Підсумок накопичених даних ---\n");
    printf("Кількість збережених елементів: %zu (фінальна місткість: %zu)\n", count, capacity);
    printf("Елементи буфера: [ ");
    for (size_t i = 0; i < count; i++) {
        printf("%d%s", buffer[i], (i + 1 < count) ? ", " : " ");
    }
    printf("]\n");

    /* Звільнення пам'яті та занулення покажчика */
    free(buffer);
    buffer = NULL;

    return 0;
}
