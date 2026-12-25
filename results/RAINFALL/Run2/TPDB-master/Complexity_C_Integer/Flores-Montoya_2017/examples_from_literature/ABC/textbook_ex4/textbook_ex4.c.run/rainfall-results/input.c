void textbook_ex4(int m,int n){
 int j,i;
 // >>> Infill Define <<<
 int old_rank1, old_rank2;
 int new_rank1, new_rank2;
 // >>> Infill Update Begin <<<
 // Save old ranking values at start of outer loop
 // (Will be set inside loop)
 // >>> Infill Update End <<<
 for(j= 1;j<=n;j=j+ 1){
   // compute new ranking values at start of outer loop
   new_rank1 = n - j + 1;
   new_rank2 = m; // initial rank2 for inner loop
   // save old values
   old_rank1 = new_rank1;
   old_rank2 = new_rank2;
   for(i= 1;i<=m;i=i+ 1)
     ;
   // after inner loop, update new_rank2
   new_rank2 = m - i + 1; // i == m+1
   // >>> Infill Assert <<<
   //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
   //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(j <= n));
 }
}