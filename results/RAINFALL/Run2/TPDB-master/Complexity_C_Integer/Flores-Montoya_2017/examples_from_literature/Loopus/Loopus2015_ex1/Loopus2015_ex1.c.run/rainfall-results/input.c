#include <stdlib.h>

int nondet();

void Loopus2015_ex1(int n) {
 int x = n;
 int r = 0;
 // >>> Infill Define <<<
 int old_rank1, new_rank1 = x;
 while(x > 0) {
 // >>> Infill Update Begin <<<
 old_rank1 = new_rank1;

  x = x - 1;
  r = r + 1;
  if(nondet()>0) {
   int p = r;
   while(p > 0)
     p--;
   r = 0;
  }
 // >>> Infill Update End <<<
 new_rank1 = x;
 // >>> Infill Assert <<<
 //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
 //@ assert(new_rank1 >= 0 || !(x > 0));
 } 
}