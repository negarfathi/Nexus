#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
 int old_rank1, old_rank2;
 int new_rank1 = z;
 int new_rank2 = x + y + z*z;
 while (x >= 0) {
  old_rank1 = new_rank1;
  old_rank2 = new_rank2;
  if (__VERIFIER_nondet_int() != 0) {
   x = x + y;
  } else {
   x = x + z;
  }
  y = y + z;
  z = z - 1;
  new_rank1 = z;
  new_rank2 = x + y + z*z;
  //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
  //@ assert(old_rank2 > new_rank2 && old_rank2 >= 0);
  //@ assert(new_rank1 >= 0 || !(x >= 0));
  //@ assert(new_rank2 >= 0 || !(x >= 0));
 }
 return 0;
}
