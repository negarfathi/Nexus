#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int a,int b){
    int old_rank1;
    int new_rank1 = 30 - a;
    while (a < 30) {
        old_rank1 = new_rank1;
        while (b < a) {
            if (b > 5) {
                b = b + 7;
            } else {
                b = b + 2;
            }
            if (b >= 10 && b <= 12) {
                a = a + 10;
            } else {
                a = a + 1;
            }
        }
        a = a + 2;
        b = b - 10;
        new_rank1 = 30 - a;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(a < 30));
    }
    return 0;
}
