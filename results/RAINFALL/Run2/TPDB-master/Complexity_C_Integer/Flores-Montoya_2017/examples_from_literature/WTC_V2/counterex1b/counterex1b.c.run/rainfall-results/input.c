#include <stdlib.h>

int nondet();

void counterex1b(int n,int x,int y)
{

  while(x>=0){
    while(y>=0 && nondet()>0) y--;
    x--;
// >>> Infill Define <<<
    while(y<=n && nondet()>0) y++;
// >>> Infill Update Begin <<<

  }
}
