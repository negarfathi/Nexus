
extern int __VERIFIER_nondet_int(void);

int main() {
  int i, sum, bound;
  bound = __VERIFIER_nondet_int();
  i = 0;
  sum = 0;
  // >>> Infill Define <<<
  while (i<bound) {
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    sum = sum + i;
    i = i + 1;
    // >>> Infill Assert <<<
  }
  return 0;
}
