
int nondet();

int counterex1a(int n,int b,int x,int y)
{
  while (x>=0 && 0<=y && y<=n) {
    if (b==0) {
      y++;
      if (nondet()>0) b=1;
    } else {
      y--;
      if (nondet()>0) {x--; b=0;}
    }
  }
  return 0;
}
