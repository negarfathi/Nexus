#include <stdlib.h>

int nondet();
void tick(int c);

void ex_paper1(int x,int y,int z){
    if(x<=0) return;
    if(y<=0) return;
    while(x>0) {
        x--;
        y++;
        while(nondet() && y>0){
            y--;   
            tick(2);
        }
    }
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = y;
    while(y>0){
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        y--; 
        new_rank1 = y;
        // >>> Infill Update End <<<
        for(int i=0;i<z;i++)
            tick(1);
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(y>0));
    }
}