#include <stdlib.h>

int nondet();

int counterex1a(int n,int b,int x,int y)
{
  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = (b==0) ? ((n+1)*(n+1) - y) : (x + y);
  int new_rank2 = (b==1) ? (x + y) : 0;
  // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
  old_rank2 = new_rank2;
  // >>> Infill Update End <<<
  if (b==0) {
    y++;                      /* transition t1 */
    if (nondet()>0) b=1;        /* transition t3 */
  }
  else {
    y--;                      /* transition t2 */
    if (nondet()>0) {x--; b=0;} /* transition t4 */
  }
  // >>> Infill Update Begin <<<
  new_rank1 = (b==0) ? ((n+1)*(n+1) - y) : (x + y);
  new_rank2 = (b==1) ? (x + y) : 0;
  // >>> Infill Update End <<<
  // >>> Infill Assert <<<
  //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) && old_rank1 >= 0 && old_rank2 >= 0);
  //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x>=0 && 0<=y && y<=n));
  // >>> Infill Assert <<<
  return 0;
}
