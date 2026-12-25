
int nondet();

int aaron2(int tx,int x,int y) {
  if (tx>=0) {
    // >>> Infill Define <<<
    while (x>=y) {
      // >>> Infill Update Begin <<<
      // >>> Infill Update End <<<
      if (tx<0) return 0;
      if (nondet()>0) 
      {
        x=x-1-tx;
      }
      else
      {
        y=y+1+tx;
      }
      // >>> Infill Assert <<<
    }
  }
  return 0;
}
