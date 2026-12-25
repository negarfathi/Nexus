#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int id,int maxId,int tmp){
    if(0 <= id && id < maxId) {
        tmp = id+1;
        // >>> Infill Define <<<
        int old_rank1;
        int new_rank1;
        if (tmp <= id) new_rank1 = id - tmp;
        else new_rank1 = maxId+1 - (tmp - id);
        // >>> Infill Update Begin <<<
        while(tmp!=id && __VERIFIER_nondet_int() != 0) {
            old_rank1 = new_rank1;
            if (tmp <= maxId) {
                tmp = tmp + 1;
            } else {
                tmp = 0;
            }
            // >>> Infill Update End <<<
            if (tmp <= id) new_rank1 = id - tmp;
            else new_rank1 = maxId+1 - (tmp - id);
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(tmp != id));
        }
    }
    return 0;
}
