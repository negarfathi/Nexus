void textbook_ex4(int m,int n){
 int j,i;
 // >>> Infill Define <<<
 int old_rank1, new_rank1;
 int old_rank2, new_rank2;
 new_rank1 = n;
 new_rank2 = m;
 // >>> Infill Update Begin <<<
 old_rank1 = new_rank1;
 old_rank2 = new_rank2;
 new_rank1 = n - j + 1;
 // >>> Infill Update End <<<
 new_rank2 = m - i + 1;
 // >>> Infill Assert <<<
 //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
 //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(j <= n));
 //@ assert((new_rank2 >= 0) || !(i <= m));
 for(j= 1;j<=n;j=j+ 1)
  for(i= 1;i<=m;i=i+ 1)
    ;
}