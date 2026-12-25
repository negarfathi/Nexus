#include <stdlib.h>

int nondet();

void Loopus2014_ex2(int m){
    int i=m, n = 0;   //stack = emptyStack();
    int old_rank1, new_rank1 = i;
    while (i > 0){
        old_rank1 = new_rank1;
        i--;
        if (nondet()>0)  //push
            n++;        //stack.push(element);
        else    //popMany
            while (n > 0 && nondet()>0)
                n--;    //element = stack.pop();
        new_rank1 = i;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i > 0));
    }
}