#include <stdlib.h>

void zwritehexstring_at_extracted(int len) {
    int old_rank1;
    int new_rank1 = len;
    while (len > 0) {
        old_rank1 = new_rank1;
        int len1 = (((len) < (128 / 2)) ? (len) : (128 / 2));
        int count = len1;
        do {
        } while (--count > 0);
        len -= len1;
        new_rank1 = len;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(len > 0));
    }
}