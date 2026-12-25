#include <stdlib.h>

int nondet();

void nested_loop(int n, int m, int N){
  int i, j, k;
  if(0<=n && 0<=m && 0<=N){
    i = 0;
    int old_rank1;
    int new_rank1 = n - i;
    old_rank1 = new_rank1;
    while(i<n && nondet()>0){
      j = 0;
      while(j<m && nondet()>0){
        j += 1;
        k = i;
        while(k<N && nondet()>0)
          k += 1;
        i = k;
      }
      ++i;
      new_rank1 = n - i;
      //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
      //@ assert(new_rank1 >= 0 || !(i<n && nondet()>0));
    }
  }
}