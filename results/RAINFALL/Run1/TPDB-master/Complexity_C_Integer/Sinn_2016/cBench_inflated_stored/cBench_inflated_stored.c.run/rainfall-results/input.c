#include <stdlib.h>

//taken from cBench	security_pgp_d/src/zinflate.c	inflate_stored	
//similar pattern can be found in cBench	security_pgp_d/src/zinflate.c	inflate_dynamic	

int random();

//Complexity: O(n)
void inflate_stored(int n, int k, int limit)
{
   /* unsigned n;
    unsigned w;
    register ULONG b;
    register unsigned k;
    b = bb;
    k = bk;
    w = wp;
    n = k & 7; {
	b >>= (n);*/
	k -= (n);
    //}; {
	{
	    int old_rank1;
	    int new_rank1 = 16 - k;
	    while (k < (16)) {
		old_rank1 = new_rank1;
		/*if (--incnt < 0 && FillInBuf())
			return 1;*/
		//b |= (ULONG) * inptr++ << k;
		k += 8;
		new_rank1 = 16 - k;
		//@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
		//@ assert(new_rank1 >= 0 || !(k < 16));
	    }
	}
    //}
    /*n = b & 0xffff; {
	b >>= (16);*/
	k -= (16);
    //}
    {
	// >>> Infill Define <<<
	while (k < (16)) {
	    /*if (--incnt < 0 && FillInBuf())
		return 1;*/
	    //b |= (ULONG) * inptr++ << k;
	    k += 8;
	}
    }
    if (random())//n != ((~b) & 0xffff)
	return;
    {
      //b >>= (16);
      k -= (16);
    }
	while (n-- > 0) { {
		while (k < limit) { //in original code: limit = (8)
		    /*if (--incnt < 0 && FillInBuf())
			return 1;*/
		    //b |= (ULONG) * inptr++ << k;
		    k += 8;
		}
	}
	/*slide[w++] = b;
	if (w == 8192) {
	    flush(w);
	    w = 0;
	}*/
	    {
		//b >>= (8);
		k -= (8);
	    }
	}
	/*wp = w;
	bb = b;
	bk = k;*/
	return;
}
