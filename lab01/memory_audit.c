#include <stdio.h>

int main(void) {
	// Визначення розміру типів даних
	printf("Size of char: %zu bytes\n", sizeof(char));
	printf("Size of short: %zu bytes\n", sizeof(short));
	printf("Size of int: %zu bytes\n", sizeof(int));
	printf("Size of long: %zu bytes\n", sizeof(long));
	printf("Size of long long: %zu bytes\n", sizeof(long long));
	printf("Size of float: %zu bytes\n", sizeof(float));
	printf("Size of double: %zu bytes\n", sizeof(double));
	printf("Size of void*: %zu bytes\n", sizeof(void*));

	// Демонстрація переповнення (Integer Overflow)
	unsigned char byte_test = 255;
	printf("\nOriginal byte_test: %u (Dec), 0x%02X (Hex)\n", byte_test, byte_test);

	// Додаємо одиницю до максимального значення
	byte_test = byte_test + 1;
	printf("After adding 1: %u (Dec), 0x%02X (Hex)\n", byte_test, byte_test);

	return 0;
}
