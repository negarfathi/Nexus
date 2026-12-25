#include <stdlib.h>

void jama_ex4(int a,int b,int c, int d){
 // >>> Infill Define <<<
 int old_rank1;
 int new_rank1 = b - a;
 for(int i=a;i<=b;i++)
 // >>> Infill Update Begin <<<
 old_rank1 = new_rank1;
 // >>> Infill Update End <<<
 new_rank1 = b - i;
 //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
 //@ assert(new_rank1 >= 0 || !(i <= b));
   for(int j=c;j<=d;j++)
     ;
}