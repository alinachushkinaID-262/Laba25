#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#define MAX_RAND_VAL 50

int rand10_one(int mmax);
int* rand10_array(int count, int mmax);
void print_array(const int* begin, const int* end);
int* reverse_range(int* begin, int* end, int k_pos, int n_pos);

int main(void)
{
	SetConsoleOutputCP(65001);
	SetConsoleCP(65001);
	srand((unsigned int)time(NULL));

	int size = 0;
	int k_pos = 0, n_pos = 0;

	printf("Введите размер массива (> 0): ");
	if (scanf("%d", &size) != 1 || size <= 0)
	{
		puts("Ошибка: размер должен быть целым числом > 0.");
		return 1;
	}

	int* arr = rand10_array(size, MAX_RAND_VAL);
	if (arr == NULL)
	{
		puts("Ошибка выделения памяти.");
		return 1;
	}

	puts("Исходный массив:");
	print_array(arr, arr + size);

	printf("Введите порядковые номера K и N (от 1 до %d): ", size);
	if (scanf("%d %d", &k_pos, &n_pos) != 2 ||
		k_pos < 1 || n_pos < 1 || k_pos > size || n_pos > size)
	{
		printf("Ошибка: K и N должны быть в диапазоне от 1 до %d.\n", size);
		free(arr);
		return 1;
	}

	arr = reverse_range(arr, arr + size, k_pos, n_pos);

	puts("Массив после реверса элементов от K до N:");
	print_array(arr, arr + size);

	free(arr);
	return 0;
}

int rand10_one(int mmax)
{
	if (mmax < 1)
		return 1;
	return 1 + rand() % mmax;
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

void print_array(const int* begin, const int* end)
{
	for (const int* p = begin; p < end; p++)
		printf("%3d ", *p);
	putchar('\n');
}

int* reverse_range(int* begin, int* end, int k_pos, int n_pos)
{
	if (begin == NULL || end == NULL || end <= begin)
		return begin;

	int len = (int)(end - begin);
	if (k_pos > n_pos)
	{
		int tmp = k_pos;
		k_pos = n_pos;
		n_pos = tmp;
	}

	if (k_pos < 1 || n_pos > len)
		return begin;

	int* left = begin + (k_pos - 1);
	int* right = begin + (n_pos - 1);

	while (left < right)
	{
		int tmp = *left;
		*left = *right;
		*right = tmp;
		left++;
		right--;
	}

	return begin;
}
