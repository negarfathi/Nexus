void peed_pldi09_fig4_4(int n, int m)
{
  int i=n;

  if(0 >= m) return;

// >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = i;

// >>> Infill Update Begin <<<
  while (i > 0) {
    old_rank1 = new_rank1;

// >>> Infill Update End <<<
    if (i < m)
      i=i-1;
    else
      i=i-m;
    new_rank1 = i;

// >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i > 0));
  }
}

