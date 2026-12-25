#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();

    int old_rank1, old_rank2;
    int new_rank1, new_rank2;

    while (x - y > 0) {
        old_rank1 = x - y;
        old_rank2 = (y <= 0) ? -y : 0;

        int tmp_x = y - x;
        int tmp_y = y + 1;
        x = tmp_x;
        y = tmp_y;

        new_rank1 = x - y;
        new_rank2 = (y <= 0) ? -y : 0;

        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x - y > 0));
    }
    return 0;
}
