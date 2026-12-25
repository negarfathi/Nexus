#include <stdlib.h>

void jama_ex4(int a,int b,int c, int d){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = b - a;
    int new_rank2 = d - c;
    for(int i=a;i<=b;i++)
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
      for(int j=c;j<=d;j++)
        ;
    // >>> Infill Update End <<<
    new_rank1 = b - i;
    new_rank2 = d - c;
    // >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(i <= b));
}
