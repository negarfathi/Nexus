#include <stdlib.h>

int random();

void xdr3dfcoord(int size, int limit) {
    int i = 0;
    while (i < size) {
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
        // >>> Infill Define <<<
        int old_rank1, new_rank1;
        new_rank1 = run - 0 - 1;
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        new_rank1 = run - k - 1;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0 && new_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(k < run));
        for (int k=0; k < run; k+=3) {
            // >>> Infill Update Begin <<<
            // >>> Infill Update End <<<
            // >>> Infill Assert <<<
        }
    }
}
