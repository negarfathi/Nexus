
int nondet();

int speedFails3(int x,int n,int t){
  int b = nondet();
  int b_const = b; // b is constant during the loop



  while(x>=0 && x<=n)
  {

      if(b_const>0)
      {
          x = x + t;
      }
      else
      {
          x = x - t;
      }


  }

  return 0;
}
