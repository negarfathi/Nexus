void gcd(int x, int y) {
  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = x + y;
  int new_rank2 = x;
  while (x > 0 && y > 0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    if (x > y)
      x -= y;
    else
      y -= x;
    new_rank1 = x + y;
    new_rank2 = x;
    // >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x > 0 && y > 0));
  }
}

