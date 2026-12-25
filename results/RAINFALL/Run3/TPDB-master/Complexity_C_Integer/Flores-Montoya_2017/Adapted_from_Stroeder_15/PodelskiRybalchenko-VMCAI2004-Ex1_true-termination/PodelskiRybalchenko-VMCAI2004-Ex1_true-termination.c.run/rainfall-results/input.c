#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int nondetNat,int nondetPos){
// >>> Infill Define <<<
while (i - j >= 1) {
// >>> Infill Update Begin <<<

        nondetNat = __VERIFIER_nondet_int();
        if (nondetNat < 0) {
            nondetNat = -nondetNat;
        }
		i = i - nondetNat;
		nondetPos = __VERIFIER_nondet_int();
        if (nondetPos < 0) {
            nondetPos = -nondetPos;
        }
        nondetPos = nondetPos + 1;
		j = j + nondetPos;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
	}
return 0;
}

