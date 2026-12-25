#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int k,int m,int n,int N){
    if (0 <= n && 0 <= m && 0 <= N) {
        i = 0;
        // >>> Infill Define <<<
        int old_rank1, old_rank2, old_rank3;
        int new_rank1 = n - i;
        int new_rank2 = m - j;
        int new_rank3 = N - k;
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        old_rank3 = new_rank3;
        j = 0;
        while (j < m) {
            j = j + 1;
            k = i;
            while (k < N) {
                k = k + 1;
            }
            i = k;
        }
        i = i + 1;
        // >>> Infill Update End <<<
        new_rank1 = n - i;
        new_rank2 = m - j;
        new_rank3 = N - k;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) || (old_rank1 == new_rank1 && old_rank2 == new_rank2 && old_rank3 > new_rank3)) && old_rank1 >= 0 && old_rank2 >= 0 && old_rank3 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0 && new_rank3 >= 0) || !(i < n));
    }
    return 0;
}
