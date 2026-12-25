#include <stdlib.h>

int nondet();
void tick(int c);

void ex_paper1(int x,int y,int z){
    if(x<=0) return;
    if(y<=0) return;
    while(x>0) {
        x--;
        y++;
        // >>> Infill Define <<<
        static int old_rank1, new_rank1, old_rank2, new_rank2;
        static int init_flag = 0;
        // >>> Infill Update Begin <<<
        if (!init_flag) {
            new_rank1 = x;
            new_rank2 = y;
            old_rank1 = new_rank1;
            old_rank2 = new_rank2;
            init_flag = 1;
        } else {
            old_rank1 = new_rank1;
            old_rank2 = new_rank2;
            new_rank1 = x;
            new_rank2 = y;
        }
        // >>> Infill Update End <<<
        new_rank2 = y - 1;
        // >>> Infill Assert <<<
        //@ assert(init_flag == 0 || ((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)));
        //@ assert(old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(nondet() && y>0));
        y--;   
        tick(2);
    }
    while(y>0){
        y--; 
        for(int i=0;i<z;i++)
            tick(1);
    }
}