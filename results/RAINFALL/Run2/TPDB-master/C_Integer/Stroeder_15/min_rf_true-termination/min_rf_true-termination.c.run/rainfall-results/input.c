#include <stdlib.h>

/* 
 * Terminating program which has a r.f. based on minimum
 *
 * Date: 15.12.2013
 * Author: Amir Ben-Amram, amirben@cs.mta.ac.il
 *
 */


extern int __VERIFIER_nondet_int(void);

int main()
{
    int x,y;
    int z;
   
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
   
// >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = (x < y ? x : y);
// >>> Infill Update Begin <<<
    old_rank1 = new_rank1;

      if (x>y) {
          z = y;
      } else {
          z = x;
      }
      if (__VERIFIER_nondet_int() != 0) {
          y = y+x;
          x = z-1;
          z = y+z;
      } else {
          x = y+x;
          y = z-1;
          z = x+z;
      }
// >>> Infill Update End <<<
    new_rank1 = (x < y ? x : y);
// >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(y > 0 && x > 0));
    }
    return 0;
}
