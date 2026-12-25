#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z,int n){
    int old_rank1;
    int new_rank1 = (z <= n+1) ? (n - x + n + 1 - z) : ((n - x - y) >= 0 ? (n - x - y) : 0);
    while (x + y >= 0 && x <= n) {
        old_rank1 = new_rank1;
        x = 2*x + y;
        y = z;
        z = z + 1;
        new_rank1 = (z <= n+1) ? (n - x + n + 1 - z) : ((n - x - y) >= 0 ? (n - x - y) : 0);
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x + y >= 0 && x <= n));
    }
    return 0;
}
