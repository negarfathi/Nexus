#include <stdlib.h>

int nondet();

void nested_loop(int n, int m, int N){
  int i, j, k;
  if(0<=n && 0<=m && 0<=N){
    i = 0;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = n - i;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    j = 0;
    while(j<m && nondet()>0){
      j += 1;
      k = i;
      while(k<N && nondet()>0)
        k += 1;
      i = k;
    }
    ++i;
    // >>> Infill Update End <<<
    new_rank1 = n - i;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i < n));
  }
}