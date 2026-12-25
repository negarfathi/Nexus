#include <stdlib.h>

int twn07(int a, int b, int c) {
    int old_rank1;
    int new_rank1 = a;
    while(a > 0) {
        old_rank1 = new_rank1;
        a = a - 1;
        b = b + c*c*c;
        new_rank1 = a;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(a > 0));
    }
    while(b > 0) {
        b = b - 1;
    }

    return 0;
}


