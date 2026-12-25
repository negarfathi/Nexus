#include <stdlib.h>

//taken from SPEC CPU2006	gcc/src/loop.c 	load_mems
//also appears in  SPEC CPU2006	gcc/src/flow.c 	update_life_info
//and in SPEC CPU2006	gcc/src/reload1.c 	finish_spills
//and in SPEC CPU2006	gcc/src/reload1.c 	compute_use_by_pseudos


int random();

//O(n)
void load_mems(int ptr, int word_num_, int bit_num_) {
    int old_rank1, old_rank2, old_rank3;
    int new_rank1 = ptr;
    int new_rank2 = word_num_;
    int new_rank3 = bit_num_;
    for (; ptr > 0; ptr--) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        old_rank3 = new_rank3;
        for (; word_num_ < 2; word_num_++) {
            if (random()) {
                for (; bit_num_ < (8 * 8); bit_num_++) {
                    if(random()) break;
                }
            }
            bit_num_ = 0;
        }
        word_num_ = 0;
        new_rank1 = ptr - 1;
        new_rank2 = 0;
        new_rank3 = 0;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) || (old_rank1 == new_rank1 && old_rank2 == new_rank2 && old_rank3 > new_rank3)) && old_rank1 >= 0 && old_rank2 >= 0 && old_rank3 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0 && new_rank3 >= 0) || !(ptr > 0));
    }
}