#include <stdlib.h>

int nondet();

int aaron12(int x,int y,int z) {
// >>> Infill Define <<<
	while (x>=y) {
// >>> Infill Update Begin <<<

		if (nondet()>0) {
			x=x+1;
			y=y+x;


		} else {
			x=x-z;
			y=y+(z*z);
			z=z-1;

		}


// >>> Infill Update End <<<
// >>> Infill Assert <<<
	}
	return 0;



}
