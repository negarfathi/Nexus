#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
 int old_rank1, old_rank2;
 int new_rank1 = x;
 int new_rank2 = y;
 while (x > y && y >= 1 && y <= 2) {
  old_rank1 = new_rank1;
  old_rank2 = new_rank2;
  x = x - y;
  y = __VERIFIER_nondet_int();
  new_rank1 = x;
  new_rank2 = y;
  //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
  //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x > y && y >= 1 && y <= 2));
 }
 return 0;
}


