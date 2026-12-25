#include <stdlib.h>

//taken from security_pgp_d/src/random.c 	cryptRandWriteFile	1220

//Complexity: O(n)
void cryptRandWriteFile(int bytes) {
    int old_rank1;
    int new_rank1 = bytes;
    while (bytes > 0) {
        old_rank1 = new_rank1;
        int len = (bytes < 256) ? bytes : 256;
        for (int i = 0; i < len; i++);
        bytes -= len;
        new_rank1 = bytes;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(bytes > 0));
    }
}