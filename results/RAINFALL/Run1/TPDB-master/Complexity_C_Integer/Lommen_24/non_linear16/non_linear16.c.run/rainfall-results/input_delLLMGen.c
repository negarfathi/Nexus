
extern int __VERIFIER_nondet_int(void);

int non_linear16(int x1, int x2, int y1, int y2) {
  // >>> Infill Define <<<
  // >>> Infill Update Begin <<<
  // >>> Infill Update End <<<
  // >>> Infill Assert <<<
  while(x2 < x1 && x2 > 0) {
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    x1 = 2*x1;
    x2 = 3*x2;
  }
  int t = __VERIFIER_nondet_int();
  while(y1 > 0 && t > 0) {
    y1 = y1 + y2;
    y2 = y2 - t;
    t = __VERIFIER_nondet_int();
  }
  return 0;
}
