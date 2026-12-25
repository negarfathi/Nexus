#include <stdlib.h>

void speed_popl10_simple_single_2(int n, int m)
{
  int x=0;
  int y=0;

// >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = (n - x) + (m - y);
// >>> Infill Update Begin <<<

    old_rank1 = new_rank1;

    if (x<n) {
      x=x+1; y=y+1;
    }
    else if (y<m) {
      x=x+1; y=y+1;
    }
    else
      break;

// >>> Infill Update End <<<

    new_rank1 = (n - x) + (m - y);

// >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x < n || y < m));
  }
}