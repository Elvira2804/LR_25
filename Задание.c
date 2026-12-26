#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define K 10
#define N 100
#define R 30

/* Задание 2 */
int rand10(int mmax);
double rand_double(double dmin, double dmax);
int* rand10_arr(int n, int mmax);
double* rand_double_arr(int n, double dm);

/* Задание 3 */
void build_histogram(void);

/* Индивидуальное задание */
int* cyclic_shift_k(int* begin, int* end, int step_k);

int main(void) {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    srand((unsigned int)time(NULL));

    /* ЗАДАНИЕ 1: Игра "Угадай число" */
    printf("ЗАДАНИЕ 1: Игра 'Угадай число'\n");
    int m = 1 + rand() % 10;
    int k;
    printf("Компьютер загадал число от 1 до 10. Попробуйте угадать: ");
    scanf("%d", &k);

    if (k == m) {
        printf("Поздравляю! Вы угадали число %d!\n", m);
    }
    else {
        printf("Не угадали. Было загадано число %d.\n", m);
    }

    /* ЗАДАНИЕ 2: Генерация случайных чисел */
    printf("\nЗАДАНИЕ 2: Генерация случайных чисел\n");
    printf("Одно целое (1..50): %d\n", rand10(50));
    printf("Одно вещественное (-5.0..5.0): %.3lf\n", rand_double(-5.0, 5.0));

    int n_test = 6;
    int* int_seq = rand10_arr(n_test, 20);
    if (int_seq == NULL) return 1;

    printf("Массив из %d целых (1..20): ", n_test);
    for (int i = 0; i < n_test; i++) {
        printf("%d ", int_seq[i]);
    }
    printf("\n");

    double* dbl_seq = rand_double_arr(n_test, 10.0);
    if (dbl_seq == NULL) {
        free(int_seq);
        return 1;
    }

    printf("Массив из %d вещественных (-10..10): ", n_test);
    for (int i = 0; i < n_test; i++) {
        printf("%.2lf ", dbl_seq[i]);
    }
    printf("\n");

    /* ЗАДАНИЕ 3: Гистограмма */
    printf("\nЗАДАНИЕ 3: Гистограмма частоты выпадения чисел от 1 до %d (всего %d чисел)\n", K, N);
    build_histogram();

    /* ИНДИВИДУАЛЬНОЕ ЗАДАНИЕ */
    printf("\nИНДИВИДУАЛЬНОЕ ЗАДАНИЕ: Циклическая перестановка на позициях, кратных K\n");
    int step_k;
    printf("Введите шаг кратности позиций K: ");
    scanf("%d", &step_k);

    printf("Исходный массив:    ");
    for (int i = 0; i < n_test; i++) {
        printf("%2d ", int_seq[i]);
    }
    printf("\n");

    int* shifted = cyclic_shift_k(int_seq, int_seq + n_test, step_k);

    printf("После перестановки: ");
    for (int i = 0; i < n_test; i++) {
        printf("%2d ", shifted[i]);
    }
    printf("\n");

    free(int_seq);
    free(dbl_seq);

    return 0;
}


int rand10(int mmax) {
    return 1 + rand() % mmax;
}

double rand_double(double dmin, double dmax) {
    return dmin + ((double)rand() / RAND_MAX) * (dmax - dmin);
}

int* rand10_arr(int n, int mmax) {
    int* arr = (int*)malloc(n * sizeof(int));
    if (arr == NULL) return NULL;

    for (int i = 0; i < n; i++) {
        arr[i] = rand10(mmax);
    }
    return arr;
}

double* rand_double_arr(int n, double dm) {
    double* arr = (double*)malloc(n * sizeof(double));
    if (arr == NULL) return NULL;

    for (int i = 0; i < n; i++) {
        arr[i] = rand_double(-dm, dm);
    }
    return arr;
}

void build_histogram(void) {
    int counter[K] = { 0 };
    int* array = rand10_arr(N, K);
    if (array == NULL) return;

    for (int i = 0; i < N; i++) {
        counter[array[i] - 1]++;
    }

    int nmax = 0;
    for (int i = 1; i < K; i++) {
        if (counter[i] > counter[nmax]) {
            nmax = i;
        }
    }

    for (int i = 0; i < K; i++) {
        int stars = 0;
        if (counter[nmax] > 0) {
            stars = (int)((double)counter[i] / counter[nmax] * R + 0.5);
        }

        printf("%2d (%2d раз): ", i + 1, counter[i]);
        for (int s = 0; s < stars; s++) {
            putchar('*');
        }
        putchar('\n');
    }

    free(array);
}

int* cyclic_shift_k(int* begin, int* end, int step_k) {
    int n = (int)(end - begin);
    if (n <= 1 || step_k <= 0 || step_k >= n) {
        return begin;
    }

    int last_idx = ((n - 1) / step_k) * step_k;
    if (last_idx == 0) {
        return begin;
    }

    int temp = begin[last_idx];
    for (int i = last_idx; i >= step_k; i -= step_k) {
        begin[i] = begin[i - step_k];
    }
    begin[0] = temp;

    return begin;
}
