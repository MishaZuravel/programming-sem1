#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif

#ifdef _WIN32
#include <windows.h>
#endif

#include <stdio.h>
#include <math.h>

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif

    double x_start, x_end, dx;

    printf("Введіть початкове значення X_start: ");
    if (scanf("%lf", &x_start) != 1) {
        fprintf(stderr, "Помилка: некоректне введення X_start.\n");
        return 1;
    }

    printf("Введіть кінцеве значення X_end: ");
    if (scanf("%lf", &x_end) != 1) {
        fprintf(stderr, "Помилка: некоректне введення X_end.\n");
        return 1;
    }

    printf("Введіть крок табулювання dX: ");
    if (scanf("%lf", &dx) != 1) {
        fprintf(stderr, "Помилка: некоректне введення dX.\n");
        return 1;
    }

    // Перевірка коректності меж та кроку табулювання
    if (x_start >= x_end || dx <= 0.0) {
        fprintf(stderr, "Помилка: мають виконуватись умови X_start < X_end та dX > 0.\n");
        return 1;
    }

    printf("\n+------------+----------------+\n");
    printf("| %10s | %14s |\n", "X", "Y(X)");
    printf("+------------+----------------+\n");

    double eps = dx * 1e-9;

    for (double x = x_start; x <= x_end + eps; x += dx) {
        // Корекція машинної похибки поблизу нуля
        if (fabs(x) < 1e-12) {
            x = 0.0;
        }

        if (x <= 0.0) {
            double y = 1.0 - x * x;
            printf("| %10.4lf | %14.6lf |\n", x, y);
        } else if (x <= 1.0) {
            if (x < 0.0) {
                printf("| %10.4lf | [Не визначено] |\n", x);
            } else {
                double y = sqrt(x);
                printf("| %10.4lf | %14.6lf |\n", x, y);
            }
        } else {
            if (fabs(x) < 1e-15) {
                printf("| %10.4lf | [Не визначено] |\n", x);
            } else {
                double y = 1.0 / x;
                printf("| %10.4lf | %14.6lf |\n", x, y);
            }
        }
    }

    printf("+------------+----------------+\n");
    return 0;
}
