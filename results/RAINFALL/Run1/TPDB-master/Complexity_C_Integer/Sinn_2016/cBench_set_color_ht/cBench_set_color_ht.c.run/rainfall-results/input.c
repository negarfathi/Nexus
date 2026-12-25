#include <stdlib.h>

//taken from office_ghostscript/src/gxcht.c 	set_color_ht	1703,1695,1674,1668

//Complexity: O(n^2)
void set_color_ht_extracted(int h, int w) {
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = h;
    if (h < 0) return;
    for (int y = h; ;) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        --y;
        for (int x = w; x > 0;) {
            int nx = (((x) < (8)) ? (x) : (8));
            x -= nx;
            for (int i = nx; --i >= 0; ); 
        }
        if (y <= 0)
            break;
        // >>> Infill Update End <<<
        new_rank1 = y;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(y > 0));
    }
}
