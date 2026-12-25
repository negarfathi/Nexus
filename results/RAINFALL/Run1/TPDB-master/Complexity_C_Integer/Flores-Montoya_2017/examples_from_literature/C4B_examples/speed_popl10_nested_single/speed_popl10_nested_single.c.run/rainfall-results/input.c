void speed_popl10_nested_single(int n)
{
  int x=0;

// >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = n - x;
  while (x<n) {
// >>> Infill Update Begin <<<
    old_rank1 = new_rank1;

// >>> Infill Update End <<<
    x=x+1;
    while (x<n) {
      if (nondet()>0)
        break;
      x=x+1;
    }
    new_rank1 = n - x;

// >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x < n));
  }
}