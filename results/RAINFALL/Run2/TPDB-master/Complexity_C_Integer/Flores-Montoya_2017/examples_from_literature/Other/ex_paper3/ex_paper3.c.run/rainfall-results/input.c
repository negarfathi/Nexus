#include <stdlib.h>

int nondet();

void exp_paper3(int x,int y, int z){
 // >>> Infill Define <<<
 int old_rank1, new_rank1;
 new_rank1 = x;
 while(x>0) {
 // >>> Infill Update Begin <<<
 old_rank1 = new_rank1;
   if(nondet()>0){
     while(nondet()>0 && y>0 ){
        y--;   
        
     }
   }else{
   if(nondet()>0)
       y++;
   else
       y=z;
   }
  x--;
 // >>> Infill Update End <<<
 new_rank1 = x;
 // >>> Infill Assert <<<
 //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
 //@ assert(new_rank1 >= 0 || !(x > 0));
 }

}