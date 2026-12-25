
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
 // >>> Infill Define <<<
 while (x >= 0 && y >= 1) {
  // >>> Infill Update Begin <<<
  // >>> Infill Update End <<<
  x = x - y;
  y = __VERIFIER_nondet_int();
  // >>> Infill Assert <<<
 }
 return 0;
}
