#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif

#ifdef _WIN32
#include <windows.h>
#endif

#include <stdio.h>
#include <math.h>

#define MAX_ITERATIONS 100000

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif

    double x, eps;

    printf("Введіть аргумент X (область збіжності |X| < 1): ");
    if (scanf("%lf", &x) != 1) {
        fprintf(stderr, "Помилка: некоректне введення X.\n");
        return 1;
    }

    printf("Введіть бажану точність eps (наприклад, 1e-6): ");
    if (scanf("%lf", &eps) != 1) {
        fprintf(stderr, "Помилка: некоректне введення eps.\n");
        return 1;
    }

    if (eps <= 0.0) {
        fprintf(stderr, "Помилка: точність eps має бути більшою за 0.\n");
        return 1;
    }

    // Перевірка області збіжності ряду |X| < 1
    if (fabs(x) >= 1.0) {
        fprintf(stderr, "Помилка: аргумент X = %.6lf не належить області збіжності (|X| < 1).\n", x);
        return 1;
    }

    double sum = 0.0;
    double term = 1.0; // Нульовий член ряду a_0 = 1
    int iterations = 0;

    while (fabs(term) >= eps) {
        // Апаратний захист від нескінченного циклу (Timeout Guard)
        if (iterations >= MAX_ITERATIONS) {
            printf("Попередження: перевищено ліміт %d ітерацій. Точність не досягнута!\n", MAX_ITERATIONS);
            break;
        }

        sum += term;
        term = -term * x; // Рекурентний перехід: a_n = a_{n-1} * (-X)
        iterations++;
    }

    double exact = 1.0 / (1.0 + x);
    double abs_error = fabs(exact - sum);
    double rel_error = (fabs(exact) > 1e-15) ? (abs_error / fabs(exact)) * 100.0 : 0.0;

    printf("\n--- Результати обчислення ряду 1 / (1 + X) ---\n");
    printf("Аргумент X:             %.6lf\n", x);
    printf("Задана точність eps:    %.2e\n", eps);
    printf("Обчислена сума ряду:    %.10lf\n", sum);
    printf("Еталонне значення:      %.10lf\n", exact);
    printf("Абсолютна похибка:      %.2e\n", abs_error);
    printf("Відносна похибка:       %.6lf %%\n", rel_error);
    printf("Витрачено ітерацій:     %d\n", iterations);

    return 0;
}