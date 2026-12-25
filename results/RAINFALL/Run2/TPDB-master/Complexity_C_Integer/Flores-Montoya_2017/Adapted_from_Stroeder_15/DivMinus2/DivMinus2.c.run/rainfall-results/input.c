#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int ytmp,int res){
    res = 0;
    int old_rank1, new_rank1 = x - y;
    while (x >= y && y > 0) {
        old_rank1 = new_rank1;
        ytmp = y;
        while (ytmp != 0) {
            if (ytmp > 0)  {
                ytmp = ytmp - 1;
                x = x - 1;
            } else  {
                ytmp = ytmp + 1;
                x = x + 1;
            }
        }
        res = res + 1;
        new_rank1 = x - y;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= y && y > 0));
    }
    return 0;
}
