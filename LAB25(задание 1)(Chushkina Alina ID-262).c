
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#define MIN_NUM 1
#define MAX_NUM 10

int get_random_int(int low, int high);
void check_guess(int secret, int guess);

int main(void)
{
	SetConsoleOutputCP(65001);
	SetConsoleCP(65001);
	srand((unsigned int)time(NULL));

	int secret = get_random_int(MIN_NUM, MAX_NUM);
	int guess = 0;

	printf("Загадано число от %d до %d. Попробуйте угадать: ", MIN_NUM, MAX_NUM);
	if (scanf("%d", &guess) != 1)
	{
		puts("Ошибка: нужно ввести целое число.");
		return 1;
	}

	if (guess < MIN_NUM || guess > MAX_NUM)
	{
		printf("Ошибка: введите число от %d до %d.\n", MIN_NUM, MAX_NUM);
		return 1;
	}

	check_guess(secret, guess);
	return 0;
}

int get_random_int(int low, int high)
{
	return low + rand() % (high - low + 1);
}

void check_guess(int secret, int guess)
{
	if (guess == secret)
		printf("Поздравляю! Вы угадали число %d!\n", secret);
	else if (guess < secret)
		printf("Не угадали: ваше число меньше. Было загадано %d.\n", secret);
	else
		printf("Не угадали: ваше число больше. Было загадано %d.\n", secret);
}