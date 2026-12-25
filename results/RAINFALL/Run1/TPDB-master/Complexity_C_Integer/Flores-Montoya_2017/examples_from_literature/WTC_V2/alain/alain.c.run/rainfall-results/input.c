#include <stdlib.h>


int alain(int x,int y,int z,int n1,int n2)
{

  int c1, c2;
  c1 = 0;
  if(n2 <= 2*y) return 0;
  if(n2 <= z+y) return 0;
  if(z>=0 && x>=0 && y>=0 && n1>=0 && n2>=0)
    {
      // >>> Infill Define <<<
      int old_rank1;
      int new_rank1 = n1 + 1;
      // >>> Infill Update Begin <<<
      old_rank1 = new_rank1;
      // >>> Infill Update End <<<
      // >>> Infill Assert <<<
      //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
      //@ assert(new_rank1 >= 0 || !(n1 >= 0));
      while(--n1 >= 0 )
      {
          c2 = 0;
          ++c1;
          while(n2 > 0)
          {
              --n2;
              z = y;
              ++c2;
          }
          z = z+y;
          n2 = z;
      }
    }
  return 0;
}
