
void t28(int x, int y)
{
  // >>> Infill Define <<<
  while (x > y) {
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    x--;
    x += 1000;
    y += 1000;
    // >>> Infill Assert <<<
  }

  while (y > 0)
    y--;
  while (x < 0)
    x++;
}
