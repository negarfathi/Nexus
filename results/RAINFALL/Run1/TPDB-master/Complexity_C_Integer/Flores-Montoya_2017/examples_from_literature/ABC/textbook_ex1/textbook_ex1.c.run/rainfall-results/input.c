#include <stdlib.h>

void textbook_ex1(int a,int b){
int i;
// >>> Infill Define <<<
int old_rank1, new_rank1 = b - a + 1;
for(i = a; i <= b; i = i + 1)
{
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    new_rank1 = b - i;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i <= b));
}
}