#include <stdio.h>
#include <locale.h>

void task1(void)
{
    int A[50][50];
    int rows, cols;

    printf("Введите количество строк и столбцов (2..%d): ", 50);
    scanf("%d %d", &rows, &cols);

    // Заполнение массива
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            A[i][j] = (j + 1) * 1000 + (i + 1);
        }
    }

    // Вывод таблицы
    printf("\n     ");
    for (int j = 0; j < cols; j++)
        printf("[%d]   ", j);
    printf("\n");

    for (int i = 0; i < rows; i++)
    {
        printf("[%d] ", i);
        for (int j = 0; j < cols; j++)
        {
            printf("%5d ", A[i][j]);
        }
        printf("\n");
    }

    // Элемент в предпоследнем столбце
    printf("\nЭлемент в предпоследнем столбце A[0][%d] = %d\n", cols - 2, A[0][cols - 2]);

    // Минимальный элемент
    int target_row;
    printf("\nВведите индекс строки для поиска минимума (0..%d): ", rows - 1);
    scanf("%d", &target_row);

    int min_val = A[target_row][0];
    for (int j = 1; j < cols; j++)
    {
        if (A[target_row][j] < min_val)
            min_val = A[target_row][j];
    }
    printf("Минимальный элемент в строке %d: %d\n", target_row, min_val);

    // Максимальный элемент
    int target_col;
    printf("\nВведите индекс столбца для поиска максимума (0..%d): ", cols - 1);
    scanf("%d", &target_col);

    int max_val = A[0][target_col];
    for (int i = 1; i < rows; i++)
    {
        if (A[i][target_col] > max_val)
            max_val = A[i][target_col];
    }
    printf("Максимальный элемент в столбце %d: %d\n", target_col, max_val);

    // Поиск на диагонали
    int search_val, found = 0;
    printf("\nВведите значение для поиска на диагонали: ");
    scanf("%d", &search_val);

    int diag_len = (rows < cols) ? rows : cols;
    for (int i = 0; i < diag_len; i++)
    {
        if (A[i][i] == search_val)
        {
            printf("Найдено на позиции A[%d][%d]\n", i, i);
            found = 1;
        }
    }
    if (!found)
        printf("Значение %d на диагонали не найдено.\n", search_val);
}

void fill_matrix(int A[7][7])
{
    for (int i = 0; i < 7; i++)
    {
        for (int j = 0; j < 7; j++)
        {
            A[i][j] = rand() % 21 - 10;
        }
    }
}

void print_matrix(int A[7][7], const char* title)
{
    printf("%s:\n", title);
    for (int i = 0; i < 7; i++)
    {
        for (int j = 0; j < 7; j++)
        {
            printf("%4d ", A[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void transpose_matrix(int src[7][7], int dst[7][7])
{
    for (int i = 0; i < 7; i++)
    {
        for (int j = 0; j < 7; j++)
        {
            dst[j][i] = src[i][j];
        }
    }
}

double avg_even_col3(int A[7][7])
{
    int sum = 0, count = 0;
    for (int i = 0; i < 7; i++)
    {
        if (A[i][2] % 2 == 0)
        {
            sum += A[i][2];
            count++;
        }
    }
    return (count > 0) ? (double)sum / count : 0.0;
}

int count_equal_neighbors(int A[7][7])
{
    int pairs = 0;
    for (int i = 0; i < 7; i++)
    {
        for (int j = 0; j < 7; j++)
        {
            if (j + 1 < 7 && A[i][j] == A[i][j + 1]) // сосед справа в строке
                pairs++;
            if (i + 1 < 7 && A[i][j] == A[i + 1][j]) // сосед снизу в столбце
                pairs++;
        }
    }
    return pairs;
}

void find_max_lowest(int A[7][7], int* max_r, int* max_c)
{
    int max_val = A[0][0];
    *max_r = 0;
    *max_c = 0;

    for (int i = 0; i < 7; i++)
    {
        for (int j = 0; j < 7; j++)
        {
            if (A[i][j] > max_val || (A[i][j] == max_val && i >= *max_r))
            {
                max_val = A[i][j];
                *max_r = i;
                *max_c = j;
            }
        }
    }
}

void task2()
{
    int A[7][7], T[7][7];

    fill_matrix(A);
    transpose_matrix(A, T);

    // 2.1
    print_matrix(A, "Исходный массив");
    print_matrix(T, "Транспонированный массив");

    // 2.2
    printf("2.2. Среднее арифметическое чётных элементов 3-го столбца: %.2f\n", avg_even_col3(A));

    // 2.3
    printf("2.3. Число пар одинаковых соседних элементов: %d\n", count_equal_neighbors(A));

    // 2.4
    int r, c;
    find_max_lowest(A, &r, &c);
    printf("2.4. Максимальный элемент = %d, координаты: [%d][%d] (строка %d, столбец %d)\n",
        A[r][c], r, c, r + 1, c + 1);
}

void task3()
{
    int grades[20][10];

    printf("Оценки учеников (20 учеников x 10 предметов):\n");
    for (int i = 0; i < 20; i++)
    {
        printf("Ученик %2d: ", i + 1);
        for (int j = 0; j < 10; j++)
        {
            grades[i][j] = rand() % 4 + 2;
            printf("%d ", grades[i][j]);
        }
        printf("\n");
    }

    int sum = 0;
    for (int j = 0; j < 10; j++)
    {
        sum += grades[4][j];
    }

    double avg = (double)sum / 10;
    printf("\nСредняя оценка 5-го ученика: %.2f\n", avg);
}

void main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    task1();
    task2();
    srand((unsigned int)time(NULL));
    task3();
}