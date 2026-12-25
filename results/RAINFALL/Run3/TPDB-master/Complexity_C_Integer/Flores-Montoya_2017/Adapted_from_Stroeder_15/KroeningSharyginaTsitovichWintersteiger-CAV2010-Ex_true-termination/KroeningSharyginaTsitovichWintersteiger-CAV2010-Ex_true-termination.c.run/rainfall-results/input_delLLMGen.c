
extern int __VERIFIER_nondet_int(void);

int foo(int i){
 // >>> Infill Define <<<
 while (i < 255) {
  // >>> Infill Update Begin <<<
  // >>> Infill Update End <<<
  if (__VERIFIER_nondet_int() != 0) {
      i = i + 1;
  } else {
      i = i + 2;
  }
  // >>> Infill Assert <<<
 }
 return 0;
}
