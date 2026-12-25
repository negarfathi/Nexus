
/*exmini*/

int exmini (int i,int j,int k)
{
  int tmp;

  // >>> Infill Define <<<
  // >>> Infill Update Begin <<<
  while(i<=100 && j<=k){

    tmp = i;
    i=j;
    j=tmp+1;
    k=k-1;
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
  }

  return 0;
}
