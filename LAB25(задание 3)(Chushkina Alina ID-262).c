#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#define HIST_K 10
#define SAMPLE_N 1000
#define BAR_MAX 40

int rand10_one(int mmax);
void fill_samples(int arr[], int count, int k_vals);
void calc_histogram(const int arr[], int count, int counter[], int k_vals);
void print_histogram(const int counter[], int k_vals, int bar_max);

int main(void)
{
	SetConsoleOutputCP(65001);
	SetConsoleCP(65001);
	srand((unsigned int)time(NULL));

	int samples[SAMPLE_N];
	int counter[HIST_K] = { 0 };

	fill_samples(samples, SAMPLE_N, HIST_K);
	calc_histogram(samples, SAMPLE_N, counter, HIST_K);

	printf("Гистограмма частот (%d чисел от 1 до %d):\n", SAMPLE_N, HIST_K);
	print_histogram(counter, HIST_K, BAR_MAX);

	return 0;
}

int rand10_one(int mmax)
{
	if (mmax < 1)
		return 1;
	return 1 + rand() % mmax;
}

void fill_samples(int arr[], int count, int k_vals)
{
	for (int i = 0; i < count; i++)
		arr[i] = rand10_one(k_vals);
}

void calc_histogram(const int arr[], int count, int counter[], int k_vals)
{
	for (int i = 0; i < count; i++)
	{
		int val = arr[i];
		if (val >= 1 && val <= k_vals)
			counter[val - 1]++;
	}
}

void print_histogram(const int counter[], int k_vals, int bar_max)
{
	int max_count = counter[0];
	for (int i = 1; i < k_vals; i++)
	{
		if (counter[i] > max_count)
			max_count = counter[i];
	}

	if (max_count == 0)
	{
		puts("Нет данных для построения гистограммы.");
		return;
	}

	for (int i = 0; i < k_vals; i++)
	{
		int stars = (int)((double)counter[i] / max_count * bar_max + 0.5);
		printf("%2d (%4d): ", i + 1, counter[i]);
		for (int s = 0; s < stars; s++)
			putchar('*');
		putchar('\n');
	}
}