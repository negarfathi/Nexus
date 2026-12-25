#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
 // >>> Infill Define <<<
 int old_rank1, new_rank1;
 int old_rank2, new_rank2;
 // compute initial ranking values
 new_rank1 = x + y;
 if (y <= 0) {
     new_rank2 = x - y;
 } else {
     new_rank2 = 0;
 }
 while (x + y > 0) {
 // >>> Infill Update Begin <<<
     old_rank1 = new_rank1;
     old_rank2 = new_rank2;
 // >>> Infill Update End <<<
     x = x - 1;
     y = -2*y;
     // recompute ranking after update
     new_rank1 = x + y;
     if (y <= 0) {
         new_rank2 = x - y;
     } else {
         new_rank2 = 0;
     }
 // >>> Infill Assert <<<
     //@ assert((old_rank2 > 0 && old_rank2 > new_rank2 && old_rank2 >= 0) || (old_rank2 <= 0 && old_rank1 > new_rank1 && old_rank1 >= 0));
     //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x + y > 0));
     //@ assert((old_rank1 >= 0 && old_rank2 >= 0) || !(x + y > 0));
 }
 return 0;
}
