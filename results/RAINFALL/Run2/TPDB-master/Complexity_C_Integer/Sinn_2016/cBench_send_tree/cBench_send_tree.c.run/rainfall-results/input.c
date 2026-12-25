#include <stdlib.h>

//taken from cBench security_pgp_d/src/ztrees.c	send_tree

int random();

//Complexity: O(n)
void send_tree(int max_code, int max_count, int min_count)
{
    int n;
    int count = 0;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = max_code - n;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(n <= max_code));
    for (n = 0; n <= max_code; n++) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(n <= max_code));
        if (++count < max_count && random()) {
            //continue;
        } else {
            if (count < min_count) {
                do {
                } while (--count > 0); //original code: --count != 0
            } else if (random()) {
                if (random()) {
                    count--;
                };
            }
            count = 0;
        }
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(n <= max_code));
    }
}
