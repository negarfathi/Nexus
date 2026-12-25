
void speedpldi4(int m, int n){
  int i;

  if(m <= 0) return;
  if(n <= m) return;
  i=n;
  // >>> Infill Define <<<
  while(i>0)
  // >>> Infill Update Begin <<<
  {
    if(i<m)
      --i;
    else
      i -= m;
    // >>> Infill Assert <<<
  }
}
