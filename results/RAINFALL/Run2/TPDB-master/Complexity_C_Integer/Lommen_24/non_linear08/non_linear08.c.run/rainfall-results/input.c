#include <stdlib.h>

int non_linear08(int y1, int y2, int z1, int z2, int x3) {
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = y1 + 2*y2 - x3;
    int new_rank2 = z1 - z2 - x3;
    while((x3 < y1 + 2*y2 || x3 < z1 - z2) && x3 > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        int y1_ = y1;
        int y2_ = y2;
        int z1_ = z1;
        int z2_ = z2;
        y1 = 2*y1_*y1_ + 2*y1_;
        y2 = 2*y2_ - y1_*y1_;
        z1 = z1_*z1_+z1_ - 3*z2_;
        z2 = z1_*z1_+z1_ - 3*z1_;
        x3 = 4*x3;
        // >>> Infill Update End <<<
        new_rank1 = y1 + 2*y2 - x3;
        new_rank2 = z1 - z2 - x3;
        // >>> Infill Assert <<<
        //@ assert((old_rank1 >= 0 && old_rank1 > new_rank1) || (new_rank1 < 0 && old_rank1 < 0 && old_rank2 >= 0 && old_rank2 > new_rank2));
        //@ assert((new_rank2 >= 0) || !((x3 < y1 + 2*y2 || x3 < z1 - z2) && x3 > 0));
    }
    return 0;
}


