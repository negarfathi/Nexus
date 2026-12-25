#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int y;
    int tmp;
    int xtmp;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = x + y;
    int new_rank2 = y;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0;
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !((y != 0 && x >= 0) && y >= 0));
    // >>> Infill Assert <<<
    while((y != 0 && x >= 0) && y >= 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0;
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !((y != 0 && x >= 0) && y >= 0));
        // >>> Infill Assert <<<
        tmp = y;
        xtmp = x;
        
        if (x == y) {
            y = 0;
        }
        else {
            while(xtmp>y) {
                xtmp = xtmp - y;
            }
        }
        
        y = xtmp;
        x = tmp;
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0;
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !((y != 0 && x >= 0) && y >= 0));
        // >>> Infill Assert <<<
        new_rank1 = x + y;
        new_rank2 = y;
    }
    
    return 0;
}
