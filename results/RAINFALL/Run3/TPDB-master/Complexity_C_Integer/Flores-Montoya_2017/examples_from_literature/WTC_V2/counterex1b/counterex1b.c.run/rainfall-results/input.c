#include <stdlib.h>

int nondet();

void counterex1b(int n,int x,int y)
{
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = x;
  while(x>=0){
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    while(y>=0 && nondet()>0) y--;
    x--;
    while(y<=n && nondet()>0) y++;
    new_rank1 = x;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x >= 0));
  }
}