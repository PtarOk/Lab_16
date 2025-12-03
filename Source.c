#include <stdio.h>
#include <stdlib.h>
#define _USE_MATH_DEFINES
#include <math.h>
#include <locale.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

double* full_elements(double* ptr_array, int n); // заполнение массива
double F1(double x); // функция из 8ой работы, зад. 2 по 4 варианту
double* calc_elements(double* ptr_array, int size); // новый массив с элементами в квадрате
int put_elements(double* ptr_array, int n); //вывод
double* rand_full_elements(double* ptr_array, int n);
int delete_k(double* ptr_arr, int size, int k);
double* insert(double* ptr_arr, int* size);

int main()
{
	setlocale(LC_ALL, "RUS");
	double* ptr_array;
	int size;
	printf("Введите размер массива > ");
	scanf("%d", &size);

	ptr_array = (double*)malloc(size * sizeof(double));

	if (ptr_array == NULL) {
		puts("error");
		return -1;
	}

	full_elements(ptr_array, size);
	puts("Массив A:");
	put_elements(ptr_array,size);
	puts("\nМассив B (квадрат элементов первого массива):");
	put_elements(calc_elements(ptr_array, size), size);

	rand_full_elements(ptr_array, size);
	puts("\nМассив A со случайными элементами (от -1 до 1):");
	put_elements(ptr_array, size);

	
	puts("\nМассив со случайно вставленным значением -999 (от -1 до 1):");
	put_elements(insert(ptr_array, size), size+1);

	free(ptr_array);
	return 0;
}

double F1(double x)
{ /*
  Принимает занчение и по функции возвращает рез-т
  */
	return (pow(2, x) - 2 * pow(x, 2) - 1);
}

double* full_elements(double* ptr_array, int n)
{/*
 ptr_array - указатель на массив
 n - размер массива
 */
	double a = 2.;
	int i = 0;
	while (i < n)
	{
		a += 0.02;
		ptr_array[i] = F1(a);
		i++;
	}
	return ptr_array;
} // заполнение массива

double* calc_elements(double* ptr_array, int size)
{/*
 ptr_array - указатель на массив
 n - размер массива
 возвращает указатель на новый массив с элементами первого массива в квадрате
 */
	double *ptr_array_y = (double*)realloc(ptr_array, size * sizeof(double));

	if (ptr_array_y == NULL) {
		puts("error");
		return -1;
	}
	ptr_array = ptr_array_y;
	for (int i =0; i<size; i++)
	{
		ptr_array[i] = pow(ptr_array[i],2);
	}

	return ptr_array;
}

int put_elements(double* ptr_array, int n)
{/*
 ptr_array - указатель на массив
 n - размер массива
 */
	int i = 0;
	while (i < n)
	{
		printf("Array[%d] = %.4f\n", i, (*ptr_array++)); // разадресация 
		i++;
	}
	return 1;
}; // вывод массива

double* rand_full_elements(double* ptr_array, int n)
{/*
 ptr_array - указатель на массив
 n - размер массива
 возвращает указатель на массив, в котором элементы случайные от -1 до 1
 */
	srand(time(NULL));


	for (int i = 0; i < n; i++)
	{
		ptr_array[i] = ((double)rand() / RAND_MAX) * 2.0 - 1.0; // для получения от -1 до 1 чисел
	}

	return ptr_array;
}

int delete_k(double* ptr_arr, int size, int k) { // вариант 1 "Удаление элемента с заданным номером."

	/* ptr_arr - адрес массива

	   size - число элементов

	   k - индекс удаляемого элемента  */

	int n = size - 1;

	for (int i = k; i < (size - 1); i++) ptr_arr[i] = ptr_arr[i + 1];

	return n;//возвращает число элементов массива

}

double* insert(double* ptr_arr, int size) {
	/*
	ptr_arr - адрес массива
	size - число элементов
	Случайно вставляет -999 
	*/
	int size_n = size + 1;
	double* ptr_arr_n = (double*)realloc(ptr_arr, size_n * sizeof(double));
	if (ptr_arr_n == NULL) return ptr_arr;
	ptr_arr = ptr_arr_n;

	int i_rand = rand() % (size_n);

	for (int i = size_n - 1; i >= i_rand; i--)
	{
		ptr_arr[i + 1] = ptr_arr[i];
		if (i == i_rand)
		{
			ptr_arr[i] = -999.;
			break;
		}

	}
	// при размере массива <7 почему-то крашится (мб какие-то служебные данные перезаписываются). При использовании размера массива 7 и > - всё гуд.
	return ptr_arr;
}