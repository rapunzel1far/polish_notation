#include "token.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int is_digit(char c) { return c >= '0' && c <= '9'; }
int is_alpha(char c) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'); }
int is_alnum(char c) { return is_alpha(c) || is_digit(c); }
int is_space(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r'; }

TokenType get_function_type(const char *str) {
    if (strcmp(str, "sin") == 0) return FUNC_SIN;
    if (strcmp(str, "cos") == 0) return FUNC_COS;
    if (strcmp(str, "tan") == 0) return FUNC_TAN;
    if (strcmp(str, "ctg") == 0) return FUNC_CTG;
    if (strcmp(str, "sqrt") == 0) return FUNC_SQRT;
    if (strcmp(str, "ln") == 0) return FUNC_LN;
    if (strcmp(str, "x") == 0) return TOKEN_X;
    return TOKEN_UNKNOWN;
}
// --- Проверка унарного минуса ---
int is_unary_minus(TokenType prev_type) {
    return (prev_type == TOKEN_UNKNOWN || prev_type == OP_PLUS || prev_type == OP_MINUS ||
            prev_type == OP_MULTIPLY || prev_type == OP_DIVIDE || prev_type == TOKEN_LPAREN ||
            prev_type == OP_UNARY_MINUS);
}

// --- Обработка числа ---
int process_number(const char *input, int *pos, struct token *tokens, int *tcount) {
    int start = *pos;
    while (is_digit(input[*pos])) (*pos)++;

    char numbuf[32];
    int len = *pos - start;
    strncpy(numbuf, &input[start], len);
    numbuf[len] = '\0';

    tokens[*tcount].id = TOKEN_NUMBER;
    tokens[*tcount].meaning = atoi(numbuf);
    (*tcount)++;

    return 0;
}

// --- Обработка идентификаторов и функций ---
int process_identifier(const char *input, int *pos, struct token *tokens, int *tcount) {
    int start = *pos;
    while (is_alnum(input[*pos])) (*pos)++;

    char namebuf[32];
    int len = *pos - start;
    strncpy(namebuf, &input[start], len);
    namebuf[len] = '\0';

    TokenType func_type = get_function_type(namebuf);
    if (func_type == TOKEN_UNKNOWN) return -1;  // неизвестная функция

    tokens[*tcount].id = func_type;
    tokens[*tcount].meaning = func_type;
    (*tcount)++;
    return 0;
}

// --- Обработка операторов и скобок ---
int process_operator(const char *input, int *pos, struct token *tokens, int *tcount, TokenType prev_type) {
    char c = input[*pos];
    tokens[*tcount].meaning = 0;

    switch (c) {
        case '-':
            if (is_unary_minus(prev_type)) {
                tokens[*tcount].id = OP_UNARY_MINUS;
                tokens[*tcount].meaning = '~';
            } else {
                tokens[*tcount].id = OP_MINUS;
                tokens[*tcount].meaning = '-';
            }
            break;
        case '+':
            tokens[*tcount].id = OP_PLUS;
            tokens[*tcount].meaning = '+';
            break;
        case '*':
            tokens[*tcount].id = OP_MULTIPLY;
            tokens[*tcount].meaning = '*';
            break;
        case '/':
            tokens[*tcount].id = OP_DIVIDE;
            tokens[*tcount].meaning = '/';
            break;
        case '(':
            tokens[*tcount].id = TOKEN_LPAREN;
            tokens[*tcount].meaning = '(';
            break;
        case ')':
            tokens[*tcount].id = TOKEN_RPAREN;
            tokens[*tcount].meaning = ')';
            break;
        default:
            return -1;
    }

    (*tcount)++;
    (*pos)++;
    return 0;
}

// --- Главная функция ---
int tokenize(const char *input, struct token *tokens, int max_tokens) {
    int pos = 0, tcount = 0;
    TokenType prev_type = TOKEN_UNKNOWN;

    while (input[pos] != '\0' && tcount < max_tokens) {
        if (is_space(input[pos])) {
            pos++;
            continue;
        }
        if (is_digit(input[pos])) {
            if (process_number(input, &pos, tokens, &tcount) < 0) return -1;
            prev_type = TOKEN_NUMBER;
            continue;
        }

        if (is_alpha(input[pos])) {
            if (process_identifier(input, &pos, tokens, &tcount) < 0) return -1;
            prev_type = tokens[tcount - 1].id;
            continue;
        }

        if (process_operator(input, &pos, tokens, &tcount, prev_type) < 0) return -1;

        prev_type = tokens[tcount - 1].id;
    }

    return tcount;
}
