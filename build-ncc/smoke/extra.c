#include "defs.h"
int values[3] = { 1, 2, VALUE(2) };
double pi = 3.141592653589793;
float half = 0.5f;
int choose(int x) { if (x > 0) return VALUE(x); return -1; }
