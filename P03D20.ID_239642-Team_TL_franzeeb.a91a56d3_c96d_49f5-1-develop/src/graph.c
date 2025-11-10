#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "calc.h"

// === Главная функция ===
int main() {
    char input[256];
    printf("Введите выражение: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;

    struct token tokens[128];
    int count = tokenize(input, tokens, 128);

    if (count < 0) {
        fprintf(stderr, "n/a");
    } else {
        int n_polka = 0;
        struct polka polkas[100];
        int n_token = count;

        polka(polkas, &n_polka, tokens, n_token);
        output(polkas, n_polka);
        struct DOT dots[WIDTH];
        calculate_graph(dots, polkas, n_polka);
        draw_graph(dots);
    }
    return 0;
}