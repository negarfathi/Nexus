#include <stdlib.h>

int nondet();

void Loopus2014_ex1(int n){
    int a = n, b = 0;
    int old_rank1, old_rank2;
    int new_rank1 = a;
    int new_rank2 = b;
    while (a > 0){
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        a--; b++;
        while (b > 0){
            b--;
            for (int i = n-1; i > 0; i--)
                if (a > 0 && nondet()>0){
                    a--; b++;
                }  
        } 
        new_rank1 = a;
        new_rank2 = b;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(a > 0));
    }
}