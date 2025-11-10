#include "token.h"

struct polka {
    int id;
    int meaning;
};

void polka(struct polka* polkas, int* n_polka, struct token* tokens, int n_token);
int get_precedence(int id);
int is_left_associative(int id);
void push_until_open_skobka(struct polka* polkas, int* n_polka, struct stack* stackes, int* n_stack);
void exit_or_not(struct stack* stackes, int* n_stack, struct polka* polkas, int* n_polka, int current_id);

void output(struct polka* polkas, int n_polka);