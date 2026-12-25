#include <stdlib.h>

//taken from SPEC CPU2006	gcc/src/real.c 	asctoeg

int random();

//O(n^2)
void asctoeg(int s) {
  int k = s;
  // >>> Infill Define <<<
  int old_rank1, new_rank1;
  new_rank1 = k;
  while(k > 0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    int sp = 0;
    while (sp < s && random())
      ++sp;
    --sp;
    while (sp > 0 && random())
      sp--;
    k--;
    // >>> Infill Update End <<<
    new_rank1 = k;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(k > 0));
  }
}