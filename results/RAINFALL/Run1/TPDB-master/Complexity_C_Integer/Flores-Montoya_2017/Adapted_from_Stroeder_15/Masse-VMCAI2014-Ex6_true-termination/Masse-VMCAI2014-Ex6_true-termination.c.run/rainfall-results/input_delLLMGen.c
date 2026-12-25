extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
 // >>> Infill Define <<<
 while (x >= 0) {
  // >>> Infill Update Begin <<<
  x = x + y;
  if (y >= 0) {
   y = y - 1;
  }
  // >>> Infill Update End <<<
  // >>> Infill Assert <<<
 }
 return 0;
}
