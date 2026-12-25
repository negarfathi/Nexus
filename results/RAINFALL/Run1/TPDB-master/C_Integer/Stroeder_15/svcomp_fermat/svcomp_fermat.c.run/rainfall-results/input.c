#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int MAX;
    int a, b, c;
    MAX = 1000;
    a = 1;
    b = 1;
    c = 1;
    // >>> Infill Define <<<
    int old_rank1, old_rank2, old_rank3;
    int new_rank1 = MAX - c;
    int new_rank2 = MAX - b;
    int new_rank3 = MAX - a;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    old_rank3 = new_rank3;
    // >>> Infill Update End <<<
    while (((a*a*a) != ((b*b*b)+(c*c*c))) && c <= MAX) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        old_rank3 = new_rank3;
        // >>> Infill Update End <<<
        a = a + 1;
        if (a>MAX) {
            a = 1;
            b = b + 1;
        }
        if (b>MAX) {
            b = 1;
            c = c + 1;
        }
        // >>> Infill Update End <<<
        new_rank1 = MAX - c;
        new_rank2 = MAX - b;
        new_rank3 = MAX - a;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) || (old_rank1 == new_rank1 && old_rank2 == new_rank2 && old_rank3 > new_rank3)) && old_rank1 >= 0 && old_rank2 >= 0 && old_rank3 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0 && new_rank3 >= 0) || !(c <= MAX));
    }
    return 0;
}
