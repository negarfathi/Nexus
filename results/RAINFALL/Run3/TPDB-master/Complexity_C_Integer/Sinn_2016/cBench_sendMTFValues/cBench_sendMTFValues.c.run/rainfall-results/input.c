#include <stdlib.h>

//taken from cBench	bzip2d/src/compress.c	sendMTFValues

int random();

//Complexity: O(n)
void sendMTFValues(int nGroups, int alphaSize)	{	
	int nPart;//, remF, tFreq, aFreq;
	nPart = nGroups;
	//remF = s->nMTF;
	int gs = 0;
	while (nPart > 0) {
		//tFreq = remF / nPart;
		int ge = gs - 1;
		//aFreq = 0;
		// >>> Infill Define <<<
		static int init = 0;
		static int old_rank1, new_rank1, old_rank2, new_rank2;
		if (!init) {
			old_rank1 = nPart;
			new_rank1 = nPart;
			old_rank2 = alphaSize;
			new_rank2 = alphaSize;
			init = 1;
		}
		// >>> Infill Update Begin <<<
		old_rank1 = new_rank1;
		old_rank2 = new_rank2;
		new_rank1 = nPart;
		new_rank2 = alphaSize - 1 - ge;
		// >>> Infill Update End <<<
		ge++;
		new_rank2 = alphaSize - 1 - ge;
		// >>> Infill Assert <<<
		//@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
		//@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(nPart > 0));
		//@ assert(new_rank2 >= 0 || !(ge < alphaSize - 1));
		//
		if (ge > gs && nPart != nGroups && nPart != 1
				&& ((nGroups - nPart) % 2 == 1)) {
			//aFreq -= s->mtfFreq[ge];
			ge--;
		}

		/*for (v = 0; v < alphaSize; v++)
			if (v >= gs && v <= ge)
				s->len[nPart - 1][v] = 0;
			else
				s->len[nPart - 1][v] = 15;*/
		nPart--;
		gs = ge + 1;
		//remF -= aFreq;
	}
}