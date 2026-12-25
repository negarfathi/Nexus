
extern int __VERIFIER_nondet_int(void);

int non_linear15(int x1, int x2) {
  // >>> Infill Define <<<
  while(x2 < x1 && x2 > 0) {
    // >>> Infill Update Begin <<<
    if(__VERIFIER_nondet_int()) {
      x1 = 2*x1;
      x2 = 3*x2;
    } else {
      x1 = 2*x1;
      x2 = 4*x2;
    }
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
  }
  return 0;
}
