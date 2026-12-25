#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i){
 // >>> Infill Define <<<
 int old_rank1;
 int new_rank1 = (i > 0) ? i : 0;
 while (i != 0) {
 // >>> Infill Update Begin <<<
 old_rank1 = new_rank1;
 // >>> Infill Update End <<<
 if (-5 <= i && i <= 35) {
            if (i < 0) {
                i = -5;
            } else {
                if (i > 30) {
                    i = 35;
                } else {
                    i = i-1;
                }   
            }                   
        } else {
            i = 0;
        }
 new_rank1 = (i > 0) ? i : 0;
 // >>> Infill Assert <<<
 //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
 //@ assert(new_rank1 >= 0 || !(i != 0));
    }
 return 0;
}


