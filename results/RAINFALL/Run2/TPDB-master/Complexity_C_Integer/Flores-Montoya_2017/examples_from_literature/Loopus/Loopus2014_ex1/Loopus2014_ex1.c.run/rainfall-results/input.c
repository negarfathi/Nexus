#include <stdlib.h>

int nondet();


void Loopus2014_ex1(int n){
int a = n, b = 0;
while (a > 0){
	a--; b++;
// >>> Infill Define <<<
	while (b > 0){
// >>> Infill Update Begin <<<

		b--;
		for (int i = n-1; i > 0; i--)
			if (a > 0 && nondet()>0){
				a--; b++;
			}  
// >>> Infill Update End <<<
// >>> Infill Assert <<<
		} 
	 }
}
