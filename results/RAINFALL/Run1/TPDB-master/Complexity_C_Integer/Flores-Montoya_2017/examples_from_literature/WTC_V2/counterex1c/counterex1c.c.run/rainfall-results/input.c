#include <stdlib.h>

int nondet();

int counterex1c(int n,int b,int x,int y)
{

// >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = x;
  int new_rank2 = (b==0? n-y : y);
// >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;

    if (b==0) {
      y++;                      /* transition t1 */
      if (nondet()>0) b=1;        /* transition t3 */
    }
    else if (b==1) {
      y--;                      /* transition t2 */
      if (nondet()>0) {x--; b=0;} /* transition t4 */
    }
    else break;
// >>> Infill Update End <<<
    new_rank1 = x;
    new_rank2 = (b==0? n-y : y);
// >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x>=0 && 0<=y && y<=n));
  }
  return 0;
}
