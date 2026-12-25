int speedSimpleMultipleDep(int n,int m)
{
  int x,y;
  x=0;y=0;
  int old_rank1, old_rank2;
  int new_rank1 = n - x;
  int new_rank2 = (m - y >= 0) ? (m - y) : 0;
  while (x<n)
    {
      old_rank1 = new_rank1;
      old_rank2 = new_rank2;
      if (y<m) ++y ; else {y=0;++x;};  
      new_rank1 = n - x;
      new_rank2 = (m - y >= 0) ? (m - y) : 0;
      //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
      //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(x < n));
    };
  return 0;
}

