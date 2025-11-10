#include "polka.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void output(struct polka* polkas, int n_polka) {
    printf("Polish notation: ");
    for (int i = 0; i < n_polka; i++) {
        switch (polkas[i].id) {
            case 0:
                printf("%d ", polkas[i].meaning);
                break;
            case 1:
                printf("x ");
                break;
            case 2:
                printf("+ ");
                break;
            case 3:
                printf("- ");
                break;
            case 4:
                printf("* ");
                break;
            case 5:
                printf("/ ");
                break;
            case 8:
                printf("sin ");
                break;
            case 9:
                printf("cos ");
                break;
            case 10:
                printf("tan ");
                break;
            case 11:
                printf("ctan ");
                break;
            case 12:
                printf("sqrt ");
                break;
            case 13:
                printf("ln ");
                break;
            case 14:
                printf("-");
                break;
            default:
                printf("? ");
        }
    }
    printf("\n");
}

// Получение приоритета оператора
int get_precedence(int id) {
    switch (id) {
        case 2:
        case 3:
            return 1;  // +, -
        case 4:
        case 5:
            return 2;  // *, /
        case 14:
            return 3;
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            return 4;  // функции
        default:
            return 0;
    }
}

// Проверка ассоциативности
int is_left_associative(int id) {
    return (id >= 2 && id <= 5);  // +, -, *, / - левоассоциативные
    // унарный минус (14) - правоассоциативный
}

void push_until_open_skobka(struct polka* polkas, int* n_polka, struct stack* stackes, int* n_stack) {
    while ((*n_stack) > 0 && stackes[(*n_stack) - 1].id != 6) {
        polkas[*n_polka].id = stackes[(*n_stack) - 1].id;
        polkas[*n_polka].meaning = stackes[(*n_stack) - 1].meaning;
        (*n_polka)++;
        (*n_stack)--;
    }
    if ((*n_stack) > 0 && stackes[(*n_stack) - 1].id == 6) {
        (*n_stack)--;  // Удаляем открывающую скобку
    }
    // Если после скобки функция, выталкиваем её
    if ((*n_stack) > 0 && stackes[(*n_stack) - 1].id >= 8 && stackes[(*n_stack) - 1].id <= 13) {
        polkas[*n_polka].id = stackes[(*n_stack) - 1].id;
        polkas[*n_polka].meaning = stackes[(*n_stack) - 1].meaning;
        (*n_polka)++;
        (*n_stack)--;
    }
}

void exit_or_not(struct stack* stackes, int* n_stack, struct polka* polkas, int* n_polka, int current_id) {
    while (*n_stack > 0) {
        int top_id = stackes[*n_stack - 1].id;

        // Проверяем, является ли верхний элемент оператором (но не скобкой)
        if (top_id >= 2 && top_id <= 14 && top_id != 6) {
            int top_prec = get_precedence(top_id);
            int current_prec = get_precedence(current_id);

            // Выталкиваем, если приоритет выше или равен и левоассоциативный
            if (top_prec > current_prec || (top_prec == current_prec && is_left_associative(top_id))) {
                polkas[*n_polka].id = stackes[*n_stack - 1].id;
                polkas[*n_polka].meaning = stackes[*n_stack - 1].meaning;
                (*n_polka)++;
                (*n_stack)--;
            } else {
                break;
            }
        } else {
            break;
        }
    }
}

void polka(struct polka* polkas, int* n_polka, struct token* tokens, int n_token) {
    struct stack stackes[100] = {0};
    int n_stack = 0;

    for (int i = 0; i < n_token; i++) {
        if (tokens[i].id == 0 || tokens[i].id == 1) {
            polkas[*n_polka].id = tokens[i].id;
            polkas[*n_polka].meaning = tokens[i].meaning;
            (*n_polka)++;
        } else if (tokens[i].id >= 8 &&
                   tokens[i].id <= 13) {  // токен является функцией, функцию закидываем в стек
            stackes[n_stack].id = tokens[i].id;
            stackes[n_stack].meaning = tokens[i].meaning;
            n_stack++;
        } else if (tokens[i].id == 6) {  // открывающая скобка - в стек
            stackes[n_stack].id = tokens[i].id;
            stackes[n_stack].meaning = tokens[i].meaning;
            n_stack++;
        }
        // закрывающая скобка
        else if (tokens[i].id == 7) {
            push_until_open_skobka(polkas, n_polka, stackes, &n_stack);
        }

        else if (tokens[i].id >= 2 && tokens[i].id <= 5) {
            // операторы +, -, *, /
            exit_or_not(stackes, &n_stack, polkas, n_polka, tokens[i].id);
            // Кладем текущий оператор в стек
            stackes[n_stack].id = tokens[i].id;
            stackes[n_stack].meaning = tokens[i].meaning;
            n_stack++;
        } else if (tokens[i].id == 14)  // Унарный минус
        {
            stackes[n_stack].id = tokens[i].id;
            stackes[n_stack].meaning = tokens[i].meaning;
            n_stack++;
        }
    }

    // Выталкиваем оставшиеся операторы из стека
    while (n_stack > 0) {
        if (stackes[n_stack - 1].id != 6) {
            polkas[*n_polka].id = stackes[n_stack - 1].id;
            polkas[*n_polka].meaning = stackes[n_stack - 1].meaning;
            (*n_polka)++;
        }
        n_stack--;
    }
}