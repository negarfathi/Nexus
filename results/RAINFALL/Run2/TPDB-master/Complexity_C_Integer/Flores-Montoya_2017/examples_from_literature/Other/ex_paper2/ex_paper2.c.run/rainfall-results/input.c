#include <stdlib.h>

void ex_paper2(int n){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1, new_rank2;
    new_rank1 = n;
    new_rank2 = 0;
    for(int x= 1;x<=n;x++)
    // >>> Infill Update Begin <<<
    {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        new_rank1 = n - x + 1;
        new_rank2 = 0;
        // >>> Infill Update End <<<
        for(int y=x;y<=n;y++)
            ;
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0) || !(x <= n));
    }
}