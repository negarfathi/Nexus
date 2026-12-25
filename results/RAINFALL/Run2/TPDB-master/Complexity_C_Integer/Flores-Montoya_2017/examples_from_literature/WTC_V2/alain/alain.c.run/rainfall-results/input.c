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
      int old_rank1, new_rank1, old_rank2, new_rank2;
      new_rank1 = n1;
      new_rank2 = n2;
      //@ assert(new_rank1 >= 0 && new_rank2 >= 0);
      // >>> Infill Update Begin <<<
      while(--n1 >= 0 )
      {
          old_rank1 = new_rank1;
          old_rank2 = new_rank2;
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
          // >>> Infill Update End <<<
          new_rank1 = n1;
          new_rank2 = n2;
          // >>> Infill Assert <<<
          //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
          //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(n1 >= 0));
          //@ assert((new_rank2 >= 0) || !(n2 > 0));
      }
    }
  return 0;
}
