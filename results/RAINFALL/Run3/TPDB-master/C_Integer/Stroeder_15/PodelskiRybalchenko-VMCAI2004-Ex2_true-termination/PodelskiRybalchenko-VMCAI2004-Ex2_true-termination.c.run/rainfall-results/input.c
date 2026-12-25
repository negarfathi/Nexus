#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
	int x;
    x = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = (x <= 5) ? (5 - x) : (x - 5) + 1;
    int new_rank2 = (x <= 5) ? (5 - x) : (x - 5) + 1;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    while ( x >= 0 ) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        x = -2*x + 10;
        // >>> Infill Update Begin <<<
        new_rank1 = (x <= 5) ? (5 - x) : (x - 5) + 1;
        new_rank2 = (x <= 5) ? (5 - x) : (x - 5) + 1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= 0));
        // >>> Infill Assert <<<
    }
    return 0;
}
