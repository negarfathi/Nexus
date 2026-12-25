#include <stdlib.h>

int nondet();

void serpent(int n){
  int x, y;
  if(n <= 0) return;
  y=n; x=n;
  while(x >= 0){
// >>> Infill Define <<<
W1: while(y>=0 && nondet()>0){
// >>> Infill Update Begin <<<

      --y;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    --x;
W2: while(y<=n && nondet()>0){
      ++y;
    }
  }
}
