#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int choose;
    int life;
    int death;
    int temp;
    choose = 2;
    life = 13;
    death = 17;

    int old_rank1, old_rank2;
    int new_rank1 = death;
    int new_rank2 = life;
    while (life < death) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;

        temp = death;
        death = life + 1;
        life = temp;
        
        if (choose < life || choose < death) {
            life = choose;
        }

        new_rank1 = death;
        new_rank2 = life;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(life < death));
    }
    
    return 0;
}


