#include <stdio.h>
#include <math.h>

#ifdef _WIN32
#include <windows.h>
#endif

/* Прототипи функцій */
double calc_heron_area(double a, double b, double c);
int update_degenerate_counter(int is_degenerate);

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    int n = 0;
    printf("=== Обчислення площі трикутника за формулою Герона (Варіант 9) ===\n");
    printf("Введіть кількість трикутників для перевірки: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "Помилка: введіть додатне ціле число.\n");
        return 1;
    }

    for (int i = 1; i <= n; i++) {
        double a = 0.0, b = 0.0, c = 0.0;
        printf("\nТрикутник #%d — введіть три сторони (a b c): ", i);
        if (scanf("%lf %lf %lf", &a, &b, &c) != 3) {
            fprintf(stderr, "Помилка: некоректне введення довжин сторін.\n");
            return 1;
        }

        double area = calc_heron_area(a, b, c);
        if (area < 0.0) {
            printf("Результат: трикутник зі сторонами (%.2f, %.2f, %.2f) не існує.\n", a, b, c);
        } else if (area == 0.0) {
            printf("Результат: трикутник вироджений (усі вершини на одній прямій), S = 0.0000\n");
        } else {
            printf("Результат: площа трикутника S = %.4f\n", area);
        }
    }

    printf("\nАналітика сесії: виявлено вироджених трикутників = %d\n",
           update_degenerate_counter(0));

    return 0;
}

/* Розрахунок площі за формулою Герона (передача параметрів за значенням) */
double calc_heron_area(double a, double b, double c) {
    const double EPS = 1e-9;

    if (a <= 0.0 || b <= 0.0 || c <= 0.0) {
        return -1.0;
    }
    if (a + b < c - EPS || a + c < b - EPS || b + c < a - EPS) {
        return -1.0;
    }

    /* Перевірка на виродженість (сума двох сторін дорівнює третій) */
    if (fabs((a + b) - c) <= EPS ||
        fabs((a + c) - b) <= EPS ||
        fabs((b + c) - a) <= EPS) {
        update_degenerate_counter(1);
        return 0.0;
    }

    double p = (a + b + c) / 2.0;
    return sqrt(p * (p - a) * (p - b) * (p - c));
}

/* Лічильник вироджених трикутників зі статичною локальною змінною */
int update_degenerate_counter(int is_degenerate) {
    static int degenerate_count = 0;
    if (is_degenerate) {
        degenerate_count++;
    }
    return degenerate_count;
}
