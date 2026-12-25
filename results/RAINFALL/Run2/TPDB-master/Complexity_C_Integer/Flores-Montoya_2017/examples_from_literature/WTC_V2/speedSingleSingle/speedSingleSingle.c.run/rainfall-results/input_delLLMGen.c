
int nondet();

int speedSingleSingle(int n)
{
  int x;
  x=0;
  // >>> Infill Define <<<
  while (x<n)
  // >>> Infill Update Begin <<<
  {
      if (nondet()>0) x++ ; else x++;  
  // >>> Infill Update End <<<
  // >>> Infill Assert <<<
  }
  return 0;
}
