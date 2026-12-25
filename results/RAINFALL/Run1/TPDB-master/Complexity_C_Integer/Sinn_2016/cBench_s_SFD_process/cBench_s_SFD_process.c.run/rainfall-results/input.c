#include <stdlib.h>

//taken from office_ghostscript/src/sfilter1.c 

int nondet();

//Complexity: O(n)
void s_SFD_process(int p, int rlimit, int match) {
    int old_rank1, old_rank2;
    int new_rank1 = rlimit - p;
    int new_rank2 = match;
    while (p < rlimit) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        ++p;
        if (nondet()) {
            ++match;
            if (nondet()) {
                match = 0;
            }
            continue;
        }
        /* No match here, back up to find the longest one. */
        /* This may be quadratic in string_size, but */
        /* we don't expect this to be a real problem. */
        if (match > 0) {
            while (match > 0) {
                match--;
                if ( nondet() )
                    break;
            }
            p--;
        }
        new_rank1 = rlimit - p;
        new_rank2 = match;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(p < rlimit));
    }
}