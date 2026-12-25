#include <stdlib.h>

void jama_ex3(int n){
    int old_rank1, old_rank2;
    int new_rank1 = n;
    int new_rank2 = 0;
    for(int i= 1;i<=n;i=i+ 1)
    {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        for(int j=i;j<=n;j=j+ 1)
            ;
        new_rank1 = n - i + 1;
        new_rank2 = 0;
        //@ assert((old_rank1 > new_rank1) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i <= n));
    }
}