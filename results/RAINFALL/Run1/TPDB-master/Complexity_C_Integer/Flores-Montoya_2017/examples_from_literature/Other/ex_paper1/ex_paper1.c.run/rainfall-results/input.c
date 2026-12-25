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
    int old_rank1, new_rank1 = y;
    while(y>0){
        old_rank1 = new_rank1;
        y--; 
        for(int i=0;i<z;i++)
            tick(1);
        new_rank1 = y;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(y > 0));
    }
}