#include <stdlib.h>

void jama_ex7(int n,int m){
    int i,j;
    // >>> Infill Define <<<
    int old_rank1, new_rank1;
    int old_rank2, new_rank2;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1 = n;
    old_rank2 = new_rank2 = m;
    for(i=n;i>=1;i--)
    // >>> Infill Update End <<<
    {
        // Outer loop body
        // Update ranking at start of outer iteration
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        for(j=m;j>=1;j--)
        {
            // Inner loop body
            // Update ranking at start of inner iteration
            old_rank2 = new_rank2;
            // body empty
            // Update ranking after inner iteration
            new_rank2 = j-1;
            // >>> Infill Assert <<<
            //@ assert((old_rank2 > new_rank2) && old_rank2 >= 0);
            //@ assert((new_rank2 >= 0) || !(j >= 1));
        }
        // After inner loop, j is 0
        // Update ranking after outer iteration
        new_rank1 = i-1;
        new_rank2 = 0;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i >= 1));
    }
}