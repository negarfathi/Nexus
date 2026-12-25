void jama_ex2(int n){
 // >>> Infill Define <<<
 int old_rank1, old_rank2;
 int new_rank1 = n;
 int new_rank2 = 0;
 for(int i= 1;i<=n;i=i+ 1)
 // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    new_rank1 = n - i;
    new_rank2 = 0;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i <= n));
   for(int j= 1;j<=i;j=j+ 1)
         ;
}
