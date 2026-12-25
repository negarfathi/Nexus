#include <stdlib.h>

 int nondet();

void real2(int len)
 {
   //int tab[10];
   int   tmp;
   int   again;
   int   i;
 
// >>> Infill Define <<<
   for (again = 1; again;)
// >>> Infill Update Begin <<<

     for (again = 0, i = 0; i < (len - 1); i++)
       {
         if (nondet() > nondet())
           {
             tmp = nondet();//tab[i];
             ;//tab[i] = tab[i + 1];
             ;//tab[i + 1] = tmp;
             again = 1;
           }
// >>> Infill Update End <<<
// >>> Infill Assert <<<
       }
 }