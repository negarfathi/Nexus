
/* gcd by substractions */
void gcd(int x, int y) {
  // >>> Infill Define <<<
  // >>> Infill Update Begin <<<
  while (x > 0 && y > 0) {
    if (x > y)
      x -= y;
    else
      y -= x;
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
  }
}
