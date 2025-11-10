#include <math.h>
#include <stdio.h>

#include "polka.h"

#define WIDTH 80
#define HEIGHT 25
#define PI 3.14159265358979323846

struct DOT {
    double x;
    double y;
};

double evaluate_polish(struct polka* polkas, int n_polka, double x);
void calculate_graph(struct DOT* dots, struct polka* polkas, int n_polka);
void draw_graph(struct DOT* dots);