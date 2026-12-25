
void t28(int x, int y)
{
  // >>> Infill Define <<<
  while (x > y) {
    // >>> Infill Update Begin <<<

    x--;
    x+=1000;
    y+=1000;
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
  }

  while (y>0)
    y--;
  while (x<0)
    x++;
}
