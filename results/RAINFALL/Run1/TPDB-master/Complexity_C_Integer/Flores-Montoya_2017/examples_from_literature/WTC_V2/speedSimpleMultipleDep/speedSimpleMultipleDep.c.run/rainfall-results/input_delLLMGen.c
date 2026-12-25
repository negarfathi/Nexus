
int speedSimpleMultipleDep(int n,int m)
{
  int x,y;
  x=0;y=0;
  // >>> Infill Define <<<
  while (x<n)
  // >>> Infill Update Begin <<<
    {
      if (y<m) ++y ; else {y=0;++x;};  
  // >>> Infill Update End <<<
  // >>> Infill Assert <<<
    };
  return 0;
}
