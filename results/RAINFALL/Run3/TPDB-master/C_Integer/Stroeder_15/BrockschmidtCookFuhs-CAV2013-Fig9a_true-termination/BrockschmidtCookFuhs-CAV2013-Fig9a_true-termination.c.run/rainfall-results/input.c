#include <stdlib.h>

/*
 * Program from Fig.9a of a technical report which is based on
 * 2013CAV - Brockschmidt,Cook,Fuhs - Better termination proving through cooperation
 *
 * Date: 2014
 * Author: Caterina Urban
 *
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int k, i, j, n;
	k = __VERIFIER_nondet_int();
    i = __VERIFIER_nondet_int();
    j = __VERIFIER_nondet_int();
    n = __VERIFIER_nondet_int();
	if (k >= 1) {
		i = 0;
		while (i < n) {
			j = 0;
// >>> Infill Define <<<
			while (j <= i) {
// >>> Infill Update Begin <<<

				j = j + k;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
			}
			i = i + 1;
		}
	}
	return 0;
}
