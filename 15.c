#include <stdio.h>
#include <math.h>

// Прототипы функций
void z1_static_array();
void z2_transpose_and_stats();
void z3_salaries();

int main() {
    int choice;

    do {
        printf("\n1 - Задание 1 (статический двумерный массив)\n");
        printf("2 - Задание 2 (массив 7x7 и транспонирование)\n");
        printf("3 - Задание 3, вариант 6 (зарплаты за год)\n");
        printf("0 - Выход\n");
        printf("Выбор: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                z1_static_array();
                break;
            case 2:
                z2_transpose_and_stats();
                break;
            case 3:
                z3_salaries();
                break;
            case 0:
                printf("Выход\n");
                break;
            default:
                printf("Неверный выбор\n");
                break;
        }
    } while (choice != 0);

    return 0;
}

void z1_static_array() {
    int rows, cols, rule;
    int seed = 1;

    printf("\nВведите количество строк (1..20): ");
    scanf("%d", &rows);
    printf("Введите количество столбцов (1..20): ");
    scanf("%d", &cols);

    if (rows < 1 || rows > 20 || cols < 1 || cols > 20) {
        printf("Некорректная размерность\n");
        return;
    }

    printf("Правило заполнения (1..6):\n");
    printf("1 - сумма индексов (i + j)\n");
    printf("2 - буква, номер в алфавите равен номеру столбца (j)\n");
    printf("3 - целая часть i, дробная j\n");
    printf("4 - порядковый номер в строке (j + 1) / j\n");
    printf("5 - случайное вещественное в [j + 1; j + 2]\n");
    printf("6 - единицы = i, тысячи = j\n");
    printf("Выбор: ");
    scanf("%d", &rule);

    double arr[20][20];
    char ch_arr[20][20];

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (rule == 1) {
                arr[i][j] = i + j;
            } else if (rule == 2) {
                int idx = j;
                if (idx < 1) idx = 1;
                if (idx > 26) idx = ((idx - 1) % 26) + 1;
                ch_arr[i][j] = 'a' + idx - 1;
                arr[i][j] = ch_arr[i][j];
            } else if (rule == 3) {
                double frac = (double)j;
                while (frac >= 1.0) frac /= 10.0;
                arr[i][j] = (double)i + frac;
            } else if (rule == 4) {
                if (j == 0) arr[i][j] = 0.0;
                else arr[i][j] = (double)(j + 1) / (double)j;
            } else if (rule == 5) {
                seed = (seed * 1103515245 + 12345) & 0x7fffffff;
                double r = (double)seed / 2147483647.0;
                arr[i][j] = (j + 1) + r;
            } else if (rule == 6) {
                arr[i][j] = j * 1000 + i;
            } else {
                arr[i][j] = 0.0;
            }
        }
    }

    // Таблица с индексами строк и столбцов
    printf("\n   j |");
    for (int j = 0; j < cols; j++) {
        printf(" %8d |", j);
    }
    printf("\n i   +");
    for (int j = 0; j < cols; j++) {
        printf("----------+");
    }
    printf("\n");

    for (int i = 0; i < rows; i++) {
        printf("%4d |", i);
        for (int j = 0; j < cols; j++) {
            if (rule == 2) {
                printf(" %8c |", ch_arr[i][j]);
            } else {
                printf(" %8.2f |", arr[i][j]);
            }
        }
        printf("\n");
    }

    // Отдельные элементы
    if (rule != 2) {
        printf("\nВерхний правый [0][%d]: %.2f\n", cols - 1, arr[0][cols - 1]);
        printf("Нижний левый [%d][0]: %.2f\n", rows - 1, arr[rows - 1][0]);
        printf("Нижний правый [%d][%d]: %.2f\n", rows - 1, cols - 1, arr[rows - 1][cols - 1]);
        printf("Верхний левый [0][0]: %.2f\n", arr[0][0]);

        if (rows >= 2) {
            printf("Во второй строке (i=1), например [1][0]: %.2f\n", arr[1][0]);
        }
        if (cols >= 2) {
            printf("В предпоследнем столбце (j=%d), например [0][%d]: %.2f\n",
                   cols - 2, cols - 2, arr[0][cols - 2]);
        }

        // Минимум в заданной строке
        int target_row;
        printf("\nНомер строки для поиска минимума (0..%d): ", rows - 1);
        scanf("%d", &target_row);
        if (target_row >= 0 && target_row < rows) {
            double min_val = arr[target_row][0];
            for (int j = 1; j < cols; j++) {
                if (arr[target_row][j] < min_val) min_val = arr[target_row][j];
            }
            printf("Минимум в строке %d: %.2f\n", target_row, min_val);
        }

        // Максимум в указанном столбце
        int target_col;
        printf("Номер столбца для поиска максимума (0..%d): ", cols - 1);
        scanf("%d", &target_col);
        if (target_col >= 0 && target_col < cols) {
            double max_val = arr[0][target_col];
            for (int i = 1; i < rows; i++) {
                if (arr[i][target_col] > max_val) max_val = arr[i][target_col];
            }
            printf("Максимум в столбце %d: %.2f\n", target_col, max_val);
        }

        // Поиск заданного вещественного значения на главной диагонали
        double key;
        int found = 0;
        printf("Искомое значение на диагонали: ");
        scanf("%lf", &key);
        for (int i = 0; i < rows && i < cols; i++) {
            if (fabs(arr[i][i] - key) < 1e-4) {
                printf("Найдено на диагонали в [%d][%d]: %.2f\n", i, i, arr[i][i]);
                found = 1;
            }
        }
        if (!found) {
            printf("На диагонали не найдено\n");
        }
    }
}

void z2_transpose_and_stats() {
    int a[7][7], t[7][7];
    int seed = 1;

    // Заполнение от -10 до 10
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            seed = (seed * 1103515245 + 12345) & 0x7fffffff;
            a[i][j] = (seed % 21) - 10;
            t[j][i] = a[i][j];
        }
    }

    printf("\nИсходный массив 7x7:\n");
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            printf("%4d", a[i][j]);
        }
        printf("\n");
    }

    printf("\nТранспонированный массив 7x7:\n");
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            printf("%4d", t[i][j]);
        }
        printf("\n");
    }

    // 2.2 Подсчёты
    int sum_col2_gt10 = 0;
    int sum_row3_le25 = 0;
    int cnt_row1_nonzero = 0;
    int cnt_col2_lt_m5 = 0;

    int sum_even_col3 = 0, cnt_even_col3 = 0;
    int sum_mult3_row4 = 0, cnt_mult3_row4 = 0;
    int sum_neg_row5 = 0;

    for (int i = 0; i < 7; i++) {
        if (a[i][1] > 10) sum_col2_gt10 += a[i][1];
        if (a[i][1] < -5) cnt_col2_lt_m5++;

        if (a[i][2] % 2 == 0) {
            sum_even_col3 += a[i][2];
            cnt_even_col3++;
        }
    }

    for (int j = 0; j < 7; j++) {
        if (a[2][j] <= 25) sum_row3_le25 += a[2][j];
        if (a[0][j] != 0) cnt_row1_nonzero++;

        if (a[3][j] % 3 == 0) {
            sum_mult3_row4 += a[3][j];
            cnt_mult3_row4++;
        }
        if (a[4][j] < 0) sum_neg_row5 += a[4][j];
    }

    printf("\n1) Сумма элементов 2-го столбца > 10: %d\n", sum_col2_gt10);
    printf("2) Сумма элементов 3-й строки <= 25: %d\n", sum_row3_le25);
    printf("3) Кол-во ненулевых элементов 1-й строки: %d\n", cnt_row1_nonzero);
    printf("4) Кол-во элементов 2-го столбца < -5: %d\n", cnt_col2_lt_m5);

    if (cnt_even_col3 > 0) {
        printf("5) Среднее арифм. чётных элементов 3-го столбца: %.2f\n",
               (double)sum_even_col3 / cnt_even_col3);
    } else {
        printf("5) В 3-м столбце нет чётных элементов\n");
    }

    if (cnt_mult3_row4 > 0) {
        printf("6) Среднее арифм. элементов 4-й строки, кратных 3: %.2f\n",
               (double)sum_mult3_row4 / cnt_mult3_row4);
    } else {
        printf("6) В 4-й строке нет элементов, кратных 3\n");
    }

    printf("7) Сумма отрицательных элементов 5-й строки: %d\n", sum_neg_row5);

    // 2.3 Пары одинаковых соседних элементов
    int pairs_row = 0, pairs_col = 0;
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 6; j++) {
            if (a[i][j] == a[i][j + 1]) pairs_row++;
        }
    }
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            if (a[i][j] == a[i + 1][j]) pairs_col++;
        }
    }

    printf("\nПары одинаковых соседей в строке: %d\n", pairs_row);
    printf("Пары одинаковых соседей в столбце: %d\n", pairs_col);
    printf("Всего пар одинаковых соседей (строки + столбцы): %d\n", pairs_row + pairs_col);

    // 2.4 Координаты максимума (если в столбце несколько одинаковых максимумов — самый нижний)
    int max_val = a[0][0];
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            if (a[i][j] > max_val) max_val = a[i][j];
        }
    }

    printf("\nМаксимальный элемент: %d\n", max_val);
    for (int j = 0; j < 7; j++) {
        int last_i = -1;
        for (int i = 0; i < 7; i++) {
            if (a[i][j] == max_val) last_i = i;
        }
        if (last_i != -1) {
            printf("В столбце %d самый нижний максимум: строка %d, столбец %d\n", j, last_i, j);
        }
    }
}

void z3_salaries() {
    double sal[20][12];
    int person;

    printf("\nВведите зарплаты 20 человек за 12 месяцев:\n");
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 12; j++) {
            printf("Человек %d, месяц %d: ", i + 1, j + 1);
            scanf("%lf", &sal[i][j]);
        }
    }

    printf("Номер человека (1..20): ");
    scanf("%d", &person);

    if (person < 1 || person > 20) {
        printf("Некорректный номер человека\n");
        return;
    }

    double total = 0.0;
    for (int j = 0; j < 12; j++) {
        total += sal[person - 1][j];
    }

    printf("Общая зарплата человека %d за год: %.2f\n", person, total);
}