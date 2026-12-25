
int size07(int a, int b, int c, int d) {
  // >>> Infill Define <<<
  while(a > 0) {
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    a = a - 1;
    int b_ = b;
    int c_ = c;
    b = 3*b_ + c_;
    c = -6*b_ - 2*c_;
    d = d + 2*a*a;
    // >>> Infill Assert <<<
  }
  while(b + d > 0) {
    b = b - 1;
    d = d - 1;
  }
  return 0;
}
