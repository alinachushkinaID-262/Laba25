#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <windows.h>

#define DEF_COUNT 8
#define DEF_MMAX 20
#define DEF_DM 5.0

int rand10_one(int mmax);
double rand_double_one(double dmin, double dmax);
int* rand10_array(int count, int mmax);
double* rand_double_array(int count, double dm);

int main(void)
{
	SetConsoleOutputCP(65001);
	SetConsoleCP(65001);
	srand((unsigned int)time(NULL));

	int one_i = rand10_one(DEF_MMAX);
	double one_d = rand_double_one(-DEF_DM, DEF_DM);
	printf("Одно целое [1; %d]: %d\n", DEF_MMAX, one_i);
	printf("Одно вещественное [%.1f; %.1f]: %.3f\n", -DEF_DM, DEF_DM, one_d);

	int* arr_i = rand10_array(DEF_COUNT, DEF_MMAX);
	if (arr_i == NULL)
	{
		puts("Ошибка выделения памяти для целого массива.");
		return 1;
	}
	printf("Массив целых [1; %d]: ", DEF_MMAX);
	for (int i = 0; i < DEF_COUNT; i++)
		printf("%d ", arr_i[i]);
	putchar('\n');
	free(arr_i);

	double* arr_d = rand_double_array(DEF_COUNT, DEF_DM);
	if (arr_d == NULL)
	{
		puts("Ошибка выделения памяти для вещественного массива.");
		return 1;
	}
	printf("Массив вещественных [%.1f; %.1f]: ", -DEF_DM, DEF_DM);
	for (int i = 0; i < DEF_COUNT; i++)
		printf("%.2f ", arr_d[i]);
	putchar('\n');
	free(arr_d);

	return 0;
}

int rand10_one(int mmax)
{
	if (mmax < 1)
		return 1;
	return 1 + rand() % mmax;
}

double rand_double_one(double dmin, double dmax)
{
	if (dmin > dmax)
	{
		double tmp = dmin;
		dmin = dmax;
		dmax = tmp;
	}
	return dmin + ((double)rand() / (double)RAND_MAX) * (dmax - dmin);
}

int* rand10_array(int count, int mmax)
{
	if (count <= 0 || mmax < 1)
		return NULL;

	int* arr = (int*)malloc((size_t)count * sizeof(int));
	if (arr == NULL)
		return NULL;

	for (int i = 0; i < count; i++)
		arr[i] = rand10_one(mmax);

	return arr;
}

double* rand_double_array(int count, double dm)
{
	if (count <= 0)
		return NULL;

	double amp = fabs(dm);
	double* arr = (double*)malloc((size_t)count * sizeof(double));
	if (arr == NULL)
		return NULL;

	for (int i = 0; i < count; i++)
		arr[i] = rand_double_one(-amp, amp);

	return arr;
}
