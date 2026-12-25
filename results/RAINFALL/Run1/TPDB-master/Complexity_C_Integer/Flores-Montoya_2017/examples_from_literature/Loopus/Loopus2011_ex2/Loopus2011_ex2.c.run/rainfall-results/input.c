#include <stdlib.h>

int nondet();

void Loopus2011_ex2(int r, int s) {
    int c = 4; int n; int f = 0; int d = 0;
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = c;
    int new_rank2 = s;
    // >>> Infill Update End <<<
    do {
        n = nondet();
        if (c == 1 ) break;
        if (f) c /= 2;
        if (n > r) {
            if (d == 1 && !f) {f = 1; c /= 2; }
            d = 2; s += c;
            if (s > 255) break; }
        else if (n < r) {
            if (d == 2 && !f) {f = 1; c /= 2; }
            d = 1; s -= c;
            if (s < 0) break; }
        // >>> Infill Update End <<<
        new_rank1 = c;
        new_rank2 = s;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert(new_rank1 >= 0 && new_rank2 >= 0);
        else break; }
    while (1); 
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
}