#include <stdlib.h>



int nondet();

void Loopus2015_ex1(int n) {
 int x = n;
 int r = 0;
 while(x > 0) {
  x = x - 1;
  r = r + 1;
  if(nondet()>0) {
   int p = r;
// >>> Infill Define <<<
   while(p > 0)
// >>> Infill Update Begin <<<

     p--;
   r = 0;
  }
 } 
}


