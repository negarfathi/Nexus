int loop(int x1, int x2, int x3, int x4) {
  int old_rank1, new_rank1;
  int t = x4 + 1;
  int t2 = t * t;
  int t3 = t2 * t;
  int t5 = t3 * t2;
  int t6 = t3 * t3;
  new_rank1 = x2 + t5 + t6;
  while(x2 > 0) {
    old_rank1 = new_rank1;
    if (x1 > 0) {
      x1 = x1-2;
      x4++;
      x3 = x4;
      while (x3 > 0) {
        x2 += x3;
        x3-- ;
      }
    } else {
      x2-- ;
      x1 = -x1-2; 
    }
    t = x4 + 1;
    t2 = t * t;
    t3 = t2 * t;
    t5 = t3 * t2;
    t6 = t3 * t3;
    new_rank1 = x2 + t5 + t6;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x2 > 0));
  }
  return 0;
}
