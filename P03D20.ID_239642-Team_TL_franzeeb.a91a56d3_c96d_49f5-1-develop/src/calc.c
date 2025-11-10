#include "calc.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

double evaluate_polish(struct polka* polkas, int n_polka, double x) {
    double stack[100];
    int stack_size = 0;

    for (int i = 0; i < n_polka; i++) {
        switch (polkas[i].id) {
            case 0:  // Число
                stack[stack_size++] = polkas[i].meaning;
                break;

            case 1:  // Переменная x
                stack[stack_size++] = x;
                break;

            case 2:  // Сложение
                if (stack_size < 2) return NAN;
                {
                    double b = stack[--stack_size];
                    double a = stack[--stack_size];
                    stack[stack_size++] = a + b;
                }
                break;

            case 3:  // Вычитание
                if (stack_size < 2) return NAN;
                {
                    double b = stack[--stack_size];
                    double a = stack[--stack_size];
                    stack[stack_size++] = a - b;
                }
                break;

            case 4:  // Умножение
                if (stack_size < 2) return NAN;
                {
                    double b = stack[--stack_size];
                    double a = stack[--stack_size];
                    stack[stack_size++] = a * b;
                }
                break;

            case 5:  // Деление
                if (stack_size < 2) return NAN;
                {
                    double b = stack[--stack_size];
                    if (b == 0) return NAN;
                    double a = stack[--stack_size];
                    stack[stack_size++] = a / b;
                }
                break;

            case 8:  // sin
                if (stack_size < 1) return NAN;
                {
                    double a = stack[--stack_size];
                    stack[stack_size++] = sin(a);
                }
                break;

            case 9:  // cos
                if (stack_size < 1) return NAN;
                {
                    double a = stack[--stack_size];
                    stack[stack_size++] = cos(a);
                }
                break;

            case 10:  // tan
                if (stack_size < 1) return NAN;
                {
                    double a = stack[--stack_size];
                    stack[stack_size++] = tan(a);
                }
                break;

            case 11:  // ctan
                if (stack_size < 1) return NAN;
                {
                    double a = stack[--stack_size];
                    double tan_val = tan(a);
                    if (tan_val == 0) return NAN;
                    stack[stack_size++] = 1.0 / tan_val;
                }
                break;

            case 12:  // sqrt
                if (stack_size < 1) return NAN;
                {
                    double a = stack[--stack_size];
                    if (a < 0) return NAN;
                    stack[stack_size++] = sqrt(a);
                }
                break;

            case 13:  // ln
                if (stack_size < 1) return NAN;
                {
                    double a = stack[--stack_size];
                    if (a <= 0) return NAN;
                    stack[stack_size++] = log(a);
                }
                break;

            default:
                return NAN;
        }
    }

    if (stack_size != 1) return NAN;
    return stack[0];
}

void calculate_graph(struct DOT* dots, struct polka* polkas, int n_polka) {
    double x_min = 0.0;
    double x_max = 4 * PI;

    for (int i = 0; i < WIDTH; i++) {
        double x = x_min + (x_max - x_min) * i / (WIDTH - 1);

        double y = evaluate_polish(polkas, n_polka, x);

        if (y < -1.0) y = -1.0;
        if (y > 1.0) y = 1.0;
        if (isnan(y)) y = 0.0;

        dots[i].x = x;
        dots[i].y = y;
    }
}

void draw_graph(struct DOT* dots) {
    char field[HEIGHT][WIDTH];
    double y_min = -1.0, y_max = 1.0;

    // Инициализация поля точками '.'
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            field[i][j] = '.';
        }
    }

    // Отображаем точки графика
    for (int i = 0; i < WIDTH; i++) {
        int x_screen = i;  // координата X на экране

        // Преобразование Y: ось направлена ВНИЗ
        int y_screen = (int)((dots[i].y - y_min) * (HEIGHT - 1) / (y_max - y_min));

        if (y_screen >= 0 && y_screen < HEIGHT && x_screen < WIDTH) {
            field[y_screen][x_screen] = '*';
        }
    }

    // Вывод поля
    printf("\nGraph:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(field[i][j]);
        }
        putchar('\n');
    }
}
