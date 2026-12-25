
int size05(int a, int b, int c) {
  // >>> Infill Define <<<
  while(a > 0 && c != 0) {
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    a = a - b*b;
    b = b + c*c;
    // >>> Infill Assert <<<
  }
  while(b > 0) {
    b = b - 1;
  }
  return 0;
}
