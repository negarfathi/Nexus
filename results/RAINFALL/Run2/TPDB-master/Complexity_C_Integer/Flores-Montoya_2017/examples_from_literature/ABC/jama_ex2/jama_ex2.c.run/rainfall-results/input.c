#include <stdlib.h>

void jama_ex2(int n){
    // >>> Infill Define <<<
    int old_rank1, new_rank1;
    int old_rank2, new_rank2;
    new_rank1 = n + 1; // initial value before loop
    new_rank2 = 0;
    // >>> Infill Update Begin <<<
    {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
    // >>> Infill Update End <<<
        new_rank1 = n - i + 1;
        new_rank2 = 0; // remains constant
    // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0) || !(i <= n));
        //@ assert((new_rank2 >= 0) || !(j <= i));
    }
    for(int i= 1;i<=n;i=i+ 1)
        for(int j= 1;j<=i;j=j+ 1)
            ;
}