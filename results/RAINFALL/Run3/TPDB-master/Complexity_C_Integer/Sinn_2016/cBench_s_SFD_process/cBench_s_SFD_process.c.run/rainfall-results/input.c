#include <stdlib.h>

//taken from office_ghostscript/src/sfilter1.c 

int nondet();

//Complexity: O(n)
void s_SFD_process(int p, int rlimit, int match) {
    while (p < rlimit) {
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
            // >>> Infill Define <<<
            int old_rank1, new_rank1 = match;
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            // >>> Infill Update End <<<
            match--;
            if ( nondet() )
                break;
            // >>> Infill Assert <<<
            new_rank1 = match;
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(match > 0));
        }
        p--;
    }
}