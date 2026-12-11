#ifdef _WIN32
#include <windows.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ROWS 4
#define COLS 4

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif

    int matrix[ROWS][COLS];
    long sum = 0;

    srand((unsigned int)time(NULL));

    // Заповнення матриці (Row-Major Order: зовнішній цикл — рядки, внутрішній — стовпці)
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            matrix[i][j] = rand() % 36 - 10; // діапазон [-10; 25]
            sum += matrix[i][j];
        }
    }

    double avg = (double)sum / (ROWS * COLS);

    printf("Вихідна матриця (%dx%d):\n", ROWS, COLS);
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%6d", matrix[i][j]);
        }
        printf("\n");
    }

    printf("\nСереднє арифметичне всіх елементів: %.2lf\n\n", avg);

    // Заміна нулями елементів, модуль яких менший за середнє арифметичне
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (fabs((double)matrix[i][j]) < avg) {
                matrix[i][j] = 0;
            }
        }
    }

    printf("Матриця після обробки:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%6d", matrix[i][j]);
        }
        printf("\n");
    }

    return 0;
}