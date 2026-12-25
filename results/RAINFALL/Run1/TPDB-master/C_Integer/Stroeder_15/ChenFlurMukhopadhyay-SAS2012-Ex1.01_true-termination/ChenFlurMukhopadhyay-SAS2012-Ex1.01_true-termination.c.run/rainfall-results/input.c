#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    x = __VERIFIER_nondet_int();
    int cnt = 0;
    int old_rank1, old_rank2;
    int new_rank1 = 3 - cnt;
    int new_rank2 = x;
    while (x > 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        cnt++;
        x = -2 * x + 10;
        new_rank1 = 3 - cnt;
        new_rank2 = x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 0));
        //@ assert(new_rank2 >= 0 || !(x > 0));
    }
    return 0;
}
