#include <stdlib.h>

void jama_ex3(int n){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = n; // rank for i=1
    int new_rank2 = n; // rank for j=i=1

    for(int i= 1;i<=n;i=i+ 1)
    // >>> Infill Update Begin <<<
    {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        new_rank1 = n - i + 1;
        new_rank2 = n - i + 1;
        for(int j=i;j<=n;j=j+ 1)
            ;
        // >>> Infill Update End <<<
        new_rank2 = 0;
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i <= n) || !(j <= n));
    }
}