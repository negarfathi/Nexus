
void wise(int x,int y){
  if(x<0 || y<0) return;
  // >>> Infill Define <<<
  while(x-y>2 || y-x>2)
  // >>> Infill Update Begin <<<
  {
    if(x < y) ++x;
    else ++y;
  }
  // >>> Infill Update End <<<
}
