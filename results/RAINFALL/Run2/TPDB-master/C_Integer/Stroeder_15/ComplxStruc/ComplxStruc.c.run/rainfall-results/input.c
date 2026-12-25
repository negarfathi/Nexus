#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int j;
    i = __VERIFIER_nondet_int();
    j = i;
    
// >>> Infill Define <<<
int old_rank1;
int new_rank1 = i;
    while (i > 0) {
// >>> Infill Update Begin <<<
old_rank1 = new_rank1;

// Body
        if (i >= j) {
            i = i+1;
            if (j < 5) {
                j = j+1;
                if (i-j>2) {
                    i = i+1;
                } else {
                    j = j+1;
                }
            } else {
                j = j-1;
            }
        } else {
            if (i > 0 && j < 0) {
                i = i-1;
                if (j < -1) {
                    j = j+1;
                } else {
                    i = i+1;
                }
            } else {
                i = i+1;
                if (j*2 > i) {
                    j = j-1;
                } else {
                    j = j+1;
                }
            }
        }

// >>> Infill Update End <<<
new_rank1 = i;

// >>> Infill Assert <<<
 //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
 //@ assert(new_rank1 >= 0 || !(i > 0));
    }

    return 0;
}


