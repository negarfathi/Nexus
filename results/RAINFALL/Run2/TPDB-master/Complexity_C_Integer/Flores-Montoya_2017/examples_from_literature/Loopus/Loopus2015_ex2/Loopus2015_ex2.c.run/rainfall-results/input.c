#include <stdlib.h>

int nondet();

void Loopus2015_ex2(int n, int m1,int m2) {
 if(n<0) return;
 if(m1<0) return;
 if(m2<0) return;
 int y = n;
 int x;
 if(nondet()>0)
    x = m1;
 else
  x = m2;
 while(y > 0) {
   y--;
   x = x + 2; 
  }
 int z = x;
// >>> Infill Define <<<
int old_rank1, new_rank1;
new_rank1 = z;
// >>> Infill Update Begin <<<
old_rank1 = new_rank1;
// >>> Infill Update End <<<
   z--; 
   new_rank1 = z;
// >>> Infill Assert <<<
   //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
   //@ assert(new_rank1 >= 0 || !(z > 0));
}
