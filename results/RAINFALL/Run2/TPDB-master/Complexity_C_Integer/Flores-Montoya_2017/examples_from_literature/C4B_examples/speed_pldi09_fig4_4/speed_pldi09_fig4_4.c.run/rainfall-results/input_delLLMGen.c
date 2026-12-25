void peed_pldi09_fig4_4(int n, int m)
{
  int i=n;

  if(0 >= m) return;

// >>> Infill Define <<<

// >>> Infill Update Begin <<<
  while (i > 0) {

// >>> Infill Update End <<<
    if (i < m)
      i=i-1;
    else
      i=i-m;

// >>> Infill Assert <<<
  }
}
