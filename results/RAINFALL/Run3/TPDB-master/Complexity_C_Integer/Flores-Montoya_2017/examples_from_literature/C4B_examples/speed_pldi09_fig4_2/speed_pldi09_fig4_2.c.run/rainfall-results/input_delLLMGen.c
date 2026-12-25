
void peed_pldi09_fig4_2(int n, int m)
{
  int va=n;
  int vb=0;

  if(m <= 0) return;

  // >>> Infill Define <<<
  // >>> Infill Update Begin <<<
  while (va > 0) {
    // >>> Infill Update End <<<
    if (vb < m) { 
      vb=vb+1; 
      va=va-1;
    } else {
      vb=vb-1;
      vb=0;
    }
    // >>> Infill Assert <<<
  }
}
