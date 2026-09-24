#include <stdio.h>
#include <math.h>

int main(void) {
	double l, T;
	const double pi = 3.14159;
	const double g = 9.81;

	printf("Calculation of the oscillation period of a simple pendulum\n");
	printf("Enter the length of the string l (in meters): ");

	// Зчитуємо значення та перевіряємо, чи це дійсно число
	if (scanf("%lf", &l) != 1) {
		printf("Error: Invalid input. Please enter a number.\n");
		return 1; // Завершуємо програму з кодом помилки
	}

	// Перевіряємо, щоб довжина не була від'ємною
	if (l < 0) {
		printf("Error: The length of the string cannot be negative.\n");
		return 1;
	}

	// Обчислюємо за формулою
	T = 2 * pi * sqrt(l / g);

	// Виводимо результат з точністю 3 знаки після коми
	printf("Oscillation period T: %.3lf s\n", T);

	return 0;
}
