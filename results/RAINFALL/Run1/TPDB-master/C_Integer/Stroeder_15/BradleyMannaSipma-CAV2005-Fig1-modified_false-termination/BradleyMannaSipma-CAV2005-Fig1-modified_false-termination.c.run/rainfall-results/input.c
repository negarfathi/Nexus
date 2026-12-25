#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int y1, y2;
    y1 = __VERIFIER_nondet_int();
    y2 = __VERIFIER_nondet_int();
    if (y1 >= 0 && y2 >= 0) {
        int old_rank1;
        int new_rank1 = y1 + y2;
        while (y1 != y2) {
            old_rank1 = new_rank1;
            if (y1 > y2) {
                y1 = y1 - y2;
            } else {
                y2 = y2 - y1;
            }
            new_rank1 = y1 + y2;
            //@ assert((y1 > 0 && y2 > 0 && old_rank1 > new_rank1) || !(y1 > 0 && y2 > 0));
            //@ assert(old_rank1 >= 0 && new_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(y1 != y2));
        }
    }
    return 0;
}
