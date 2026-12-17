#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

void task_1_2(void);
void task_3(void);
int* full_array(int* a, int n);
int put_array(int* a, int n);
void swap(int* a, int* b);
void sort_bubble(int* a, int n);
void sort_kokteil(int* a, int n);
void sort_select(int* a, int n);
void sort_insert(int* a, int n);
void sort_shell(int* a, int n);
void sort_quick(int* a, int left, int right);
void merge(int* a, int* b, int left, int right);
int sort_merge(int* a, int n);
int compare(const void* a, const void* b);
double time_sort(int* a, int* b, int n, int type);

int main(void)
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    srand((unsigned)time(NULL));

    task_1_2();
    task_3();

    return 0;
}

int* full_array(int* a, int n)
{
    for (int i = 0; i < n; i++)
        a[i] = rand() % 20001 - 10000;

    return a;
}

int put_array(int* a, int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("%7d", a[i]);
        if ((i + 1) % 10 == 0)
            printf("\n");
    }
    if (n % 10 != 0)
        printf("\n");

    return n;
}

void swap(int* a, int* b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void sort_bubble(int* a, int n)
{
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (a[j] > a[j + 1])
                swap(&a[j], &a[j + 1]);
}

void sort_kokteil(int* a, int n)
{
    int left = 0, right = n - 1, flag;

    while (left < right)
    {
        flag = 0;
        for (int i = left; i < right; i++)
            if (a[i] > a[i + 1])
            {
                swap(&a[i], &a[i + 1]);
                flag = 1;
            }

        if (flag == 0)
            break;

        right--;
        flag = 0;

        for (int i = right; i > left; i--)
            if (a[i - 1] > a[i])
            {
                swap(&a[i - 1], &a[i]);
                flag = 1;
            }

        left++;
        if (flag == 0)
            break;
    }
}

void sort_select(int* a, int n)
{
    int k;

    for (int i = 0; i < n - 1; i++)
    {
        k = i;
        for (int j = i + 1; j < n; j++)
            if (a[j] < a[k])
                k = j;

        swap(&a[i], &a[k]);
    }
}

void sort_insert(int* a, int n)
{
    int temp, j;

    for (int i = 1; i < n; i++)
    {
        temp = a[i];
        j = i - 1;
        while (j >= 0 && a[j] > temp)
        {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = temp;
    }
}

void task_1_2(void)
{
    int n, show, * a, * b;
    double t;
    const char* names[] = { "Пузырьковая сортировка", "Шейкерная сортировка", "Сортировка выбором", "Сортировка вставками" };

    printf("\nЗадания 1 и 2\n");
    printf("Введите размер массива (1-10000): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 10000)
    {
        printf("Неверный размер массива\n");
        return;
    }

    a = (int*)malloc(n * sizeof(int));
    b = (int*)malloc(n * sizeof(int));
    if (a == NULL || b == NULL)
    {
        printf("Ошибка выделения памяти\n");
        free(a);
        free(b);
        return;
    }

    full_array(a, n);
    show = n;
    if (n > 30)
    {
        show = 30;
        printf("Выводятся первые 30 элементов каждого массива.\n");
    }

    printf("Исходный массив:\n");
    put_array(a, show);

    for (int i = 0; i < 4; i++)
    {
        t = time_sort(a, b, n, i);
        printf("\n%s:\n", names[i]);
        if (t >= 0)
        {
            put_array(b, show);
            printf("Время = %.8f с\n", t);
        }
        else
            printf("Ошибка сортировки или измерения\n");
    }

    free(a);
    free(b);
}

void sort_shell(int* a, int n)
{
    int temp, j;

    for (int h = n / 2; h > 0; h /= 2)
        for (int i = h; i < n; i++)
        {
            temp = a[i];
            j = i;
            while (j >= h && a[j - h] > temp)
            {
                a[j] = a[j - h];
                j -= h;
            }
            a[j] = temp;
        }
}

void sort_quick(int* a, int left, int right)
{
    if (left >= right)
        return;

    int i = left, j = right;
    int x = a[(left + right) / 2];

    while (i <= j)
    {
        while (a[i] < x)
            i++;
        while (a[j] > x)
            j--;

        if (i <= j)
        {
            swap(&a[i], &a[j]);
            i++;
            j--;
        }
    }

    if (left < j)
        sort_quick(a, left, j);
    if (i < right)
        sort_quick(a, i, right);
}

void merge(int* a, int* b, int left, int right)
{
    if (left >= right)
        return;

    int mid = (left + right) / 2;
    merge(a, b, left, mid);
    merge(a, b, mid + 1, right);

    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right)
    {
        if (a[i] <= a[j])
            b[k++] = a[i++];
        else
            b[k++] = a[j++];
    }

    while (i <= mid)
        b[k++] = a[i++];
    while (j <= right)
        b[k++] = a[j++];

    for (i = left; i <= right; i++)
        a[i] = b[i];
}

int sort_merge(int* a, int n)
{
    if (n < 2)
        return 1;

    int* b = (int*)malloc(n * sizeof(int));
    if (b == NULL)
        return 0;

    merge(a, b, 0, n - 1);
    free(b);

    return 1;
}

int compare(const void* a, const void* b)
{
    int x = *(const int*)a;
    int y = *(const int*)b;

    if (x > y)
        return 1;
    if (x < y)
        return -1;

    return 0;
}

double time_sort(int* a, int* b, int n, int type)
{
    for (int i = 0; i < n; i++)
        b[i] = a[i];

    clock_t t = clock();

    switch (type)
    {
    case 0:
        sort_bubble(b, n);
        break;
    case 1:
        sort_kokteil(b, n);
        break;
    case 2:
        sort_select(b, n);
        break;
    case 3:
        sort_insert(b, n);
        break;
    case 4:
        sort_shell(b, n);
        break;
    case 5:
        sort_quick(b, 0, n - 1);
        break;
    case 6:
        if (sort_merge(b, n) == 0)
            return -1;
        break;
    case 7:
        qsort(b, n, sizeof(int), compare);
        break;
    default:
        return -1;
    }

    clock_t end = clock();
    if (t == (clock_t)-1 || end == (clock_t)-1)
        return -1;

    double time = (double)(end - t) / CLOCKS_PER_SEC;

    for (int i = 1; i < n; i++)
        if (b[i] < b[i - 1])
            return -1;

    return time;
}

void task_3(void)
{
    int size[] = { 1000, 10000 };
    int count[] = { 50, 10 };
    const char* names[] = { "Шелла", "Хоара", "Слиянием", "qsort" };

    printf("\nЗадание 3 (вариант 3)\n");
    printf("Сравнение быстрых сортировок\n");

    for (int k = 0; k < 2; k++)
    {
        int n = size[k], runs = count[k];
        double sum[4] = { 0, 0, 0, 0 }, t;
        int* a = (int*)malloc(n * sizeof(int));
        int* b = (int*)malloc(n * sizeof(int));

        if (a == NULL || b == NULL)
        {
            printf("Ошибка выделения памяти\n");
            free(a);
            free(b);
            return;
        }

        for (int i = 0; i < runs; i++)
        {
            full_array(a, n);

            for (int j = 0; j < 4; j++)
            {
                t = time_sort(a, b, n, j + 4);
                if (t < 0)
                {
                    printf("Ошибка сортировки или измерения\n");
                    free(a);
                    free(b);
                    return;
                }
                sum[j] += t;
            }
        }

        printf("\nРазмер массива: %d | Запусков: %d\n", n, runs);
        for (int j = 0; j < 4; j++)
            printf("%s: %.8f с\n", names[j], sum[j] / runs);

        free(a);
        free(b);
    }
}
