#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int MAX,int a,int b,int c){
    MAX = 1000;
    a = 1;
    b = 1;
    c = 1;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = (MAX - c) * (MAX + 1) * (MAX + 1) + (MAX - b) * (MAX + 1) + (MAX - a);
    while (((a*a*a) != ((b*b*b)+(c*c*c))) && c <= MAX) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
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
        // >>> Infill Assert <<<
        new_rank1 = (MAX - c) * (MAX + 1) * (MAX + 1) + (MAX - b) * (MAX + 1) + (MAX - a);
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(c <= MAX));
    }
    return 0;
}
