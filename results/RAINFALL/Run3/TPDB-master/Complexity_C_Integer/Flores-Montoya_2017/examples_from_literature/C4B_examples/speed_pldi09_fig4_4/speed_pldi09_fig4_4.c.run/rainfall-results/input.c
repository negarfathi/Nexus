void peed_pldi09_fig4_4(int n, int m)
{
  int i=n;

  if(0 >= m) return;

// >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = i;
// >>> Infill Update Begin <<<

    old_rank1 = new_rank1;

    if (i < m)
      i=i-1;
    else
      i=i-m;

// >>> Infill Update End <<<
    new_rank1 = i;

// >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i > 0));
  }
}