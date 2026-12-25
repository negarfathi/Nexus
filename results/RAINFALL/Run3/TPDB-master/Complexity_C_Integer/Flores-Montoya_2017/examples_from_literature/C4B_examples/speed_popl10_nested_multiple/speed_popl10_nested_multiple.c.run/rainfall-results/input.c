void speed_popl10_nested_multiple(int x, int n, int y, int m)
{
  // >>> Infill Define <<<
  int old_rank1, new_rank1 = n - x;
  while (x<n) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    while (y<m) {
      if (nondet()>0)
        break;
      y=y+1;
    }
    x=x+1;
    new_rank1 = n - x;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x < n));
  }
}