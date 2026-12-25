
int twn03(int a, int b, int c) {
  if(a > 0) {
    // >>> Infill Define <<<
    while(c > 0) {
      // >>> Infill Update Begin <<<
      // >>> Infill Update End <<<
      a = a + c;
      c = c - 1;
      // >>> Infill Assert <<<
    }
    while(a < b*b) {
      a = 5*a + c*c;
      b = 2*b;
    }
  }
  return 0;
}
