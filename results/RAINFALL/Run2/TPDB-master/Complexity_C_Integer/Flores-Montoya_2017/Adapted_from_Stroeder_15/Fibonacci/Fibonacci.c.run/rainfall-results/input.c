#include <stdlib.h>
extern int __VERIFIER_nondet_int(void);

int is_fibonacci(int n) {
    int a = 0;
    int b = 1;
    int old_rank1, new_rank1;
    new_rank1 = n - b;
    while (b < n) {
        old_rank1 = new_rank1;
        int c = a + b;
        a = b;
        b = c;
        new_rank1 = n - b;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(b < n));
    }
    return b == n;
}

int foo(int n,int i,int j,int t){
    if (n <= 0) return 0;
    if (!is_fibonacci(n)) return 0;
    i = 0;
    j = 1;
    t = 0;
    int old_rank1, new_rank1;
    new_rank1 = n - j;
    while (j != n) {
        old_rank1 = new_rank1;
        t = j + i;
        i = j;
        j = t;
        new_rank1 = n - j;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(j != n));
    }
    return 0;
}