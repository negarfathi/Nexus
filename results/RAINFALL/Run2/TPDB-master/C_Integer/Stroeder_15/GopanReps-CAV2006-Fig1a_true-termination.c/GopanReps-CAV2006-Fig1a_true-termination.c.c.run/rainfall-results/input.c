#include <stdlib.h>

/*
 * Program from Fig.1a of
 * 2006CAV - Gopan,Reps - Lookahead Widening
 *
 * Date: 2014-06-22
 * Author: Caterina Urban, Matthias Heizmann
 *
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y;
	x = 0;
    y = 0;
// >>> Infill Define <<<
	while (y >= 0) {
// >>> Infill Update Begin <<<

		if (x <= 50) {
			y = y + 1;
		} else {
			y = y - 1;
		}
		x = x + 1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
	}
	return 0;
}
