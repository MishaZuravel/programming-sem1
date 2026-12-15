#include <stdio.h>
#include <stddef.h>

#ifdef _WIN32
#include <windows.h>
#endif

/* Прототипи функцій роботи з буфером виключно через покажчики */
int cyclic_shift_right(int *start_ptr, size_t count);
void print_buffer_pointers(const char *title, const int *start_ptr, const int *end_ptr);

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif

    int buffer[8] = {10, 20, 30, 40, 50, 60, 70, 80};
    const size_t n = sizeof(buffer) / sizeof(*buffer);
    int *start_ptr = buffer;
    int *end_ptr = start_ptr + n;

    printf("=== Циклічний зсув буфера вправо через арифметику покажчиків (Варіант 9) ===\n\n");
    print_buffer_pointers("Початковий стан буфера:", start_ptr, end_ptr);

    if (cyclic_shift_right(start_ptr, n) == 0) {
        print_buffer_pointers("\nПісля 1-го циклічного зсуву вправо:", start_ptr, end_ptr);
    }

    if (cyclic_shift_right(start_ptr, n) == 0) {
        print_buffer_pointers("\nПісля 2-го циклічного зсуву вправо:", start_ptr, end_ptr);
    }

    return 0;
}

/* Циклічний зсув масиву вправо на 1 позицію від кінця до початку без використання [] */
int cyclic_shift_right(int *start_ptr, size_t count) {
    if (start_ptr == NULL || count == 0) {
        return 1;
    }
    if (count == 1) {
        return 0;
    }

    int *end_ptr = start_ptr + count;
    int *curr_ptr = end_ptr - 1;
    int saved_last = *curr_ptr;

    /* Рух від кінцевої адреси до початкової з використанням тимчасового покажчика */
    while (curr_ptr > start_ptr) {
        int *prev_ptr = curr_ptr - 1;
        *curr_ptr = *prev_ptr;
        curr_ptr--;
    }

    *start_ptr = saved_last;
    return 0;
}

/* Вивід буфера через ітератор ptr++, зміщення *(start_ptr + i) та ptrdiff_t */
void print_buffer_pointers(const char *title, const int *start_ptr, const int *end_ptr) {
    if (start_ptr == NULL || end_ptr == NULL || start_ptr >= end_ptr) {
        return;
    }

    printf("%s\n", title);
    for (const int *ptr = start_ptr; ptr < end_ptr; ptr++) {
        ptrdiff_t index = ptr - start_ptr;
        printf("  [offset +%td | addr %p] значення = %d (перевірка *(base+%td) = %d)\n",
               index, (const void *)ptr, *ptr, index, *(start_ptr + index));
    }
}