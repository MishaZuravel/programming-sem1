#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#endif

/* Прототип функції розкладання часу доби за адресою (Варіант 9) */
int parse_day_time(const int *total_seconds, int *hours, int *minutes, int *seconds);

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    int input_sec = 0;
    int h = 0, m = 0, s = 0;

    printf("=== Конвертація часу доби через Out-покажчики (Варіант 9) ===\n");
    printf("Введіть кількість секунд від початку доби (0..86399): ");
    if (scanf("%d", &input_sec) != 1) {
        fprintf(stderr, "Помилка: введено нечислове значення.\n");
        return 1;
    }

    int status = parse_day_time(&input_sec, &h, &m, &s);
    if (status == 0) {
        printf("Успіх (код %d): %d сек = %02d год : %02d хв : %02d сек\n",
               status, input_sec, h, m, s);
    } else {
        printf("Помилка (код %d): значення %d виходить за межі доби [0..86399].\n",
               status, input_sec);
    }

    /* Перевірка граничних та аварійних випадків (вихід за межі доби та NULL) */
    printf("\n--- Перевірка граничних та помилкових умов ---\n");
    int border_sec = 86399;
    if (parse_day_time(&border_sec, &h, &m, &s) == 0) {
        printf("Тест 86399 сек -> %02d:%02d:%02d (код повернення: 0)\n", h, m, s);
    }

    int invalid_sec = 90000;
    int err_range = parse_day_time(&invalid_sec, &h, &m, &s);
    printf("Тест 90000 сек -> код повернення: %d (помилка меж доби)\n", err_range);

    int err_null = parse_day_time(NULL, &h, &m, &s);
    printf("Тест NULL-покажчика -> код повернення: %d (захист пам'яті спрацював)\n", err_null);

    return 0;
}

/* Функція приймає захищений const-покажчик на вхідні секунди
   та записує результати у три Out-параметри через розіменування */
int parse_day_time(const int *total_seconds, int *hours, int *minutes, int *seconds) {
    if (total_seconds == NULL || hours == NULL || minutes == NULL || seconds == NULL) {
        return 1;
    }
    if (*total_seconds < 0 || *total_seconds >= 86400) {
        return 1;
    }

    *hours = *total_seconds / 3600;
    *minutes = (*total_seconds % 3600) / 60;
    *seconds = *total_seconds % 60;

    return 0;
}