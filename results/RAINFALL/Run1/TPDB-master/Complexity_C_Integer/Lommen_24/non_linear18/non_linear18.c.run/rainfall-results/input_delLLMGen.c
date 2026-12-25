
int non_linear18(int x1, int x2, int x3) {
  // >>> Infill Define <<<
  while(x3 > 0) {
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    int x1_ = x1;
    int x2_ = x2;
    x1 = x1_ + 2*x2_;
    x2 = 3*x1_ + 4*x2_;
    x3 = x3 - 1;
    // >>> Infill Assert <<<
  }
  while(x1 > 0) {
    x1 = x1 - 1;
  }
  return 0;
}
