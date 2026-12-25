#include <stdlib.h>

/*
 * Date: 2014-02-16
 * Author: heizmann@informatik.uni-freiburg.de
 *
 */


extern int __VERIFIER_nondet_int(void);

int main()
{
	int x;
    x = 0;
    int old_rank1;
    int new_rank1 = x;
	while (x >= 0) {
        old_rank1 = new_rank1;
		x = x - 1;
        new_rank1 = x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= 0));
	}
	return 0;
}

