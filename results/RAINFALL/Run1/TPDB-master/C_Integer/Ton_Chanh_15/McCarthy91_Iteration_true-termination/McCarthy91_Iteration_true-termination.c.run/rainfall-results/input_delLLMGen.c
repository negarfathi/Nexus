
/*
 * Date: 07/07/2015
 * Created by: Ton Chanh Le (chanhle@comp.nus.edu.sg)
 */


extern int __VERIFIER_nondet_int(void);

int main() {
  int c, n;
  c = 1;
  n = __VERIFIER_nondet_int();
  // >>> Infill Define <<<
  while (c > 0) {
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    if (n > 100) {
      n = n - 10;
      c = c - 1;
    } else {
      n = n + 11;
      c = c + 1;
    }
    // >>> Infill Assert <<<
  }
  return 0;
}
