#include <stdlib.h>

void jama_ex2(int n){
    int old_rank1;
    int new_rank1 = n - 1;
    for(int i= 1;i<=n;i=i+ 1){
        old_rank1 = new_rank1;
        for(int j= 1;j<=i;j=j+ 1)
            ;
        new_rank1 = n - (i + 1);
        //@ assert((old_rank1 > new_rank1) && old_rank1 >= 0);
        //@ assert((new_rank1 >= 0) || !(i <= n));
    }
}