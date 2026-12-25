#include <stdlib.h>

void cryptRandWriteFile(int bytes) {
    int old_rank1, old_rank2;
    int new_rank1 = bytes;
    int new_rank2 = 0;
    while (bytes > 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        int len = (bytes < 256) ? bytes : 256;
        for (int i = 0; i < len; i++);
        bytes -= len;
        new_rank1 = bytes;
        new_rank2 = 0;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(bytes > 0));
    }
}