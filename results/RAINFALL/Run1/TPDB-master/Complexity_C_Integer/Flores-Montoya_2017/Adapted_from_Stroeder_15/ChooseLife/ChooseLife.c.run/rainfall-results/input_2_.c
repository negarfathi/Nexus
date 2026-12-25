#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int choose,int life,int death,int temp){
    choose = 2;
    life = 13;
    death = 17;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = death;
    while (life < death) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        temp = death;
        death = life + 1;
        life = temp;
        
        if (choose < life || choose < death) {
            life = choose;
        }
        new_rank1 = death;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(life < death));
    }
    return 0;
}


