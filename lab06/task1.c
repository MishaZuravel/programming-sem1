#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

void print_array(const char *label, const double *arr, size_t n);

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    int n_input = 0;
    printf("=== Динамічний масив double через malloc() (Варіант 9) ===\n");
    printf("Введіть кількість елементів масиву N: ");
    if (scanf("%d", &n_input) != 1 || n_input <= 0) {
        fprintf(stderr, "Помилка: розмір масиву N має бути цілим додатним числом.\n");
        return 1;
    }

    size_t n = (size_t)n_input;

    /* Виділення динамічної пам'яті в купі */
    double *arr = (double *)malloc(n * sizeof(double));
    if (arr == NULL) {
        fprintf(stderr, "Критична помилка: дефіцит оперативної пам'яті (malloc повернув NULL).\n");
        return 1;
    }

    /* Заповнення масиву та обчислення загальної суми */
    double sum = 0.0;
    printf("Введіть %zu дійсних чисел (через пробіл або Enter):\n", n);
    for (size_t i = 0; i < n; i++) {
        printf("  arr[%zu] = ", i);
        if (scanf("%lf", &arr[i]) != 1) {
            fprintf(stderr, "Помилка: некоректне числове значення.\n");
            free(arr);
            arr = NULL;
            return 1;
        }
        sum += arr[i];
    }

    double mean = sum / (double)n;
    print_array("\nПочатковий масив:", arr, n);
    printf("Середнє арифметичне всього масиву: %.4f\n", mean);

    /* Заміна всіх від'ємних елементів середнім арифметичним значенням */
    size_t replaced_count = 0;
    for (size_t i = 0; i < n; i++) {
        if (arr[i] < 0.0) {
            arr[i] = mean;
            replaced_count++;
        }
    }

    printf("Кількість замінених від'ємних елементів: %zu\n", replaced_count);
    print_array("Модифікований масив:", arr, n);

    /* Звільнення ресурсів та примусове занулення покажчика */
    free(arr);
    arr = NULL;

    return 0;
}

void print_array(const char *label, const double *arr, size_t n) {
    if (arr == NULL) {
        return;
    }
    printf("%s [ ", label);
    for (size_t i = 0; i < n; i++) {
        printf("%.2f%s", arr[i], (i + 1 < n) ? ", " : " ");
    }
    printf("]\n");
}