void gcd(int x, int y) {
  // >>> Infill Define <<<
  while (x > 0 && y > 0) {
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    if (x > y)
      x -= y;
    else
      y -= x;
    // >>> Infill Assert <<<
  }
}
