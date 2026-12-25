#include <stdlib.h>

int nondet();
void ex_paper1(int i,int n,int fwd){

// >>> Infill Define <<<
int old_rank1;
int new_rank1 = (fwd>0 ? n - i : i);
 while(0<i && i<n){
// >>> Infill Update Begin <<<
old_rank1 = new_rank1;

//   if(fwd>0)
//     ++i;
//   else
//     --i;
   if(fwd>0)
     ++i;
   else
     --i;
// >>> Infill Update End <<<
new_rank1 = (fwd>0 ? n - i : i);
// >>> Infill Assert <<<
 //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
 //@ assert(new_rank1 >= 0 || !(0<i && i<n));
 }
  
   
}

