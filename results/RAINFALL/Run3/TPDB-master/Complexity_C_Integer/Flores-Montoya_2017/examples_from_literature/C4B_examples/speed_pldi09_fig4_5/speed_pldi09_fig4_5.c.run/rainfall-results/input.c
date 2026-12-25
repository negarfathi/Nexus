#include <stdlib.h>



void peed_pldi09_fig4_5(int n, int m, int dir)
{
  int i;

  if (0 >= m) return;
  if (m >= n) return;

  i = m;

// >>> Infill Define <<<
  while (0 < i && i < n) {
// >>> Infill Update Begin <<<

    if (dir == 1)
      i++;
    else
      i--;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
  }
}
