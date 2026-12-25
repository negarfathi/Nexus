#include <stdlib.h>

//taken from office_ghostscript/src/gxcht.c 	set_color_ht	1703,1695,1674,1668

//Complexity: O(n^2)
void set_color_ht_extracted(int h, int w) {
    for (int y = h; ;) {
        --y;
        // >>> Infill Define <<<
        int old_rank1, old_rank2;
        int new_rank1 = y;
        int new_rank2 = w;
        old_rank1 = y + 1;
        // >>> Infill Update Begin <<<
        old_rank2 = new_rank2;
        int nx = (((x) < (8)) ? (x) : (8));
        x -= nx;
        for (int i = nx; --i >= 0; ); 
        // >>> Infill Update End <<<
        new_rank2 = x;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(y > 0));
    }
    if (y <= 0)
        break;
}
