void jama_ex6(int a,int b,int c, int d){
int i,j,k;
// >>> Infill Define <<<
int old_rank1, old_rank2, old_rank3;
int new_rank1, new_rank2, new_rank3;
// >>> Infill Update Begin <<<

  for( i=a;i<=b;i++){
    // >>> Infill Update Begin <<< (outer)
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    old_rank3 = new_rank3;
    // >>> Infill Update End <<< (outer)
    new_rank1 = b - i;
    new_rank2 = d - c; // will be updated in inner loop
    new_rank3 = (i + c) - (i - c); // will be updated in inner loop
    // >>> Infill Assert <<< (outer)
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) || (old_rank1 == new_rank1 && old_rank2 == new_rank2 && old_rank3 > new_rank3)) && old_rank1 >= 0 && old_rank2 >= 0 && old_rank3 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0 && new_rank3 >= 0) || !(i <= b));
    for( j=c;j<=d;j++){
      // >>> Infill Update Begin <<< (inner j)
      old_rank1 = new_rank1;
      old_rank2 = new_rank2;
      old_rank3 = new_rank3;
      // >>> Infill Update End <<< (inner j)
      new_rank1 = b - i;
      new_rank2 = d - j;
      new_rank3 = (i + j) - (i - j);
      // >>> Infill Assert <<< (inner j)
      //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) || (old_rank1 == new_rank1 && old_rank2 == new_rank2 && old_rank3 > new_rank3)) && old_rank1 >= 0 && old_rank2 >= 0 && old_rank3 >= 0);
      //@ assert((new_rank1 >= 0 && new_rank2 >= 0 && new_rank3 >= 0) || !(j <= d));
      for(k=i-j;k<=i+j;k++){
        // >>> Infill Update Begin <<< (inner k)
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        old_rank3 = new_rank3;
        // >>> Infill Update End <<< (inner k)
        new_rank1 = b - i;
        new_rank2 = d - j;
        new_rank3 = (i + j) - k;
        // >>> Infill Assert <<< (inner k)
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) || (old_rank1 == new_rank1 && old_rank2 == new_rank2 && old_rank3 > new_rank3)) && old_rank1 >= 0 && old_rank2 >= 0 && old_rank3 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0 && new_rank3 >= 0) || !(k <= i + j));
      }
    }
  }
}