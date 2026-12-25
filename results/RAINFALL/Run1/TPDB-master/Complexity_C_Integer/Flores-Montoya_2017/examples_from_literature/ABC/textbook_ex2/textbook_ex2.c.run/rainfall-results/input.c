#include <stdlib.h>

void textbook_ex2(int n){
   int i,j;
   // >>> Infill Define <<<
   int old_rank1, old_rank2;
   int new_rank1, new_rank2;
   new_rank1 = n-1;
   new_rank2 = 1;
   for( i= 0;i<=n-1;i=i+ 1)
   // >>> Infill Update Begin <<<
   {
     old_rank1 = new_rank1;
     old_rank2 = new_rank2;

     for(j= 0;j<=i;j=j+ 1)
            ;
   // >>> Infill Update End <<<
     new_rank1 = n-1 - i;
     new_rank2 = i - j + 1;
   // >>> Infill Assert <<<
     //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
     //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i <= n-1));
   }
}