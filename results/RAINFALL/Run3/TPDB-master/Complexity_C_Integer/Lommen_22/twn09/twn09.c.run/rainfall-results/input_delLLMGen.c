
int twn09(int a, int b, int c) {
  if(a > 0) {
    // >>> Infill Define <<<
    while(c > 0) {
      // >>> Infill Update Begin <<<
      // >>> Infill Update End <<<
      a = a + c;
      c = c - 1;
      // >>> Infill Assert <<<
    }
    if(c <= 0) {
        while(a < b*b) {
            c = -2*b;
            a = 5*a;
            c = b + c;
            a = a + c*c*c*c;
            b = 2*b;
            c = b + c;
        }
    }
  }
  return 0;
}
