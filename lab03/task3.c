#ifdef _WIN32
#include <windows.h>
#endif

#include <stdio.h>

#define MAX_LEN 255

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    // Буфер із запасом під нуль-термінатор за правилом N + 1 байт
    char str[MAX_LEN + 1];

    printf("Введіть рядок тексту:\n> ");
    if (fgets(str, sizeof(str), stdin) == NULL) {
        fprintf(stderr, "Помилка зчитування рядка.\n");
        return 1;
    }

    // Прибираємо символ переведення рядка '\n', який додає fgets
    int i = 0;
    while (str[i] != '\0') {
        if (str[i] == '\n' || str[i] == '\r') {
            str[i] = '\0';
            break;
        }
        i++;
    }

    printf("\nВихідний рядок:\n%s\n", str);

    // Ручне видалення знаків пунктуації (. , - ! ?) методом двох індексів
    int read_idx = 0;
    int write_idx = 0;

    while (str[read_idx] != '\0') {
        char ch = str[read_idx];
        if (ch != '.' && ch != ',' && ch != '-' && ch != '!' && ch != '?') {
            str[write_idx] = ch;
            write_idx++;
        }
        read_idx++;
    }
    str[write_idx] = '\0'; // Обов'язкове збереження нуль-термінатора

    printf("\nРядок після видалення пунктуації:\n%s\n", str);

    return 0;
}