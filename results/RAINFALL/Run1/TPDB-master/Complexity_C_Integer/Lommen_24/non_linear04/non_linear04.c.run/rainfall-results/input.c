#include <stdlib.h>

int bitlen(int n) {
    int len = 0;
    while (n > 0) {
        len++;
        n >>= 1;
    }
    return len;
}

int max_int(int a, int b) {
    return (a > b) ? a : b;
}

int non_linear04(int x1, int x2, int x3) {
    int old_rank1;
    int new_rank1 = bitlen(max_int(x1, x2)) - bitlen(x3);
    while ((x3 < x1 || x3 < x2) && x3 > 0) {
        old_rank1 = new_rank1;
        x1 = 2 * x1;
        x2 = 3 * x2;
        x3 = 4 * x3;
        new_rank1 = bitlen(max_int(x1, x2)) - bitlen(x3);
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !((x3 < x1 || x3 < x2) && x3 > 0));
    }
    return 0;
}