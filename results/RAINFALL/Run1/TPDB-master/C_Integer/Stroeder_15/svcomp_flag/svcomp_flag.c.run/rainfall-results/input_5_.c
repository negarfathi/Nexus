#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int flag;
    int c, x, y;
    flag = 1;
    c = 0;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();

    int old_rank1, old_rank2;
    int new_rank1 = (flag == 1) ? ((y - x) > 0 ? (y - x) : 0) : 0;
    int new_rank2 = flag;

    while (flag != 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;

        if (x >= y) {
            flag = 0;
        }
        x = x + 1;
        c = c + 1;

        new_rank1 = (flag == 1) ? ((y - x) > 0 ? (y - x) : 0) : 0;
        new_rank2 = flag;

        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert(new_rank1 >= 0 && new_rank2 >= 0 || !(flag != 0));
    }
    return 0;
}


