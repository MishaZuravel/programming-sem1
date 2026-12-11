#ifdef _WIN32
#include <windows.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 15

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif

    int arr[SIZE];

    // Ініціалізація генератора випадкових чисел
    srand((unsigned int)time(NULL));

    // Заповнення масиву випадковими числами з діапазону [-50; 50]
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 101 - 50;
    }

    printf("Вихідний масив:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%4d ", arr[i]);
    }
    printf("\n\n");

    // Циклічний зсув праворуч на 1 позицію (останній елемент стає нульовим)
    int last = arr[SIZE - 1];
    for (int i = SIZE - 1; i > 0; i--) {
        arr[i] = arr[i - 1];
    }
    arr[0] = last;

    printf("Масив після циклічного зсуву праворуч на 1 позицію:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%4d ", arr[i]);
    }
    printf("\n");

    return 0;
}