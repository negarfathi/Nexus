#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    x = __VERIFIER_nondet_int();
    int phase = 0;
    int old_rank1, old_rank2, old_rank3;
    int new_rank1, new_rank2, new_rank3;
    new_rank1 = (phase == 0) ? 1 : 0;
    new_rank2 = (phase == 0) ? (100 - x) : 0;
    new_rank3 = (x <= 100) ? 1 : 0;
    while (x <= 100) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        old_rank3 = new_rank3;
        if (__VERIFIER_nondet_int() != 0) {
            x = -2 * x + 2;
        } else {
            x = -3 * x - 2;
        }
        phase = 1;
        new_rank1 = (phase == 0) ? 1 : 0;
        new_rank2 = (phase == 0) ? (100 - x) : 0;
        new_rank3 = (x <= 100) ? 1 : 0;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) || (old_rank1 == new_rank1 && old_rank2 == new_rank2 && old_rank3 > new_rank3)) && old_rank1 >= 0 && old_rank2 >= 0 && old_rank3 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0 && new_rank3 >= 0) || !(x <= 100));
    }
    return 0;
}
