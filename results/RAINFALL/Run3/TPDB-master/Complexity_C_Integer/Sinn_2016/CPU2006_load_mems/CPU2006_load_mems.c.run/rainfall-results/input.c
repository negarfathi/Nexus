#include <stdlib.h>

//taken from SPEC CPU2006	gcc/src/loop.c 	load_mems
//also appears in  SPEC CPU2006	gcc/src/flow.c 	update_life_info
//and in SPEC CPU2006	gcc/src/reload1.c 	finish_spills
//and in SPEC CPU2006	gcc/src/reload1.c 	compute_use_by_pseudos


int random();

//O(n)
void load_mems(int ptr, int word_num_, int bit_num_) {

// >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = ptr;
// >>> Infill Update Begin <<<

    for (; ptr > 0; ptr--) {
        old_rank1 = new_rank1;

        for (; word_num_ < 2; word_num_++) {
            if (random()) {
                for (; bit_num_ < (8 * 8); bit_num_++) {
                    if(random()) break;
                }
            }
            bit_num_ = 0;
        }
        word_num_ = 0;

// >>> Infill Update End <<<
        new_rank1 = ptr - 1;

// >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(ptr > 0));
    }
}