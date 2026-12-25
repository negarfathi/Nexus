#include <stdlib.h>

int random();

void xdr3dfcoord(int size, int limit) {
    int i = 0;
    int old_rank1, new_rank1 = size - i;
    while (i < size) {
        old_rank1 = new_rank1;
        int is_small = 0;
        if (i + 1 < size) {
            if (random()) {
                is_small = 1;
            }
        }
        i++;
        int run = 0;
        while (is_small && run < limit) {
            run++;
            i++;
            is_small = 0;
            if (i < size &&
                random()) {
                is_small = 1;
            }
        }
        for (int k=0; k < run; k+=3) {
        }
        new_rank1 = size - i;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i < size));
    }
}