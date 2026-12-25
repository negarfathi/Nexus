
/* An example that looks simple, given to me by Genady Trifon
 * Date: 15.12.2013
 * Author: Amir Ben-Amram, amirben@cs.mta.ac.il
 *
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int i, j;
    j = 1;
    i = 10000;
    // >>> Infill Define <<<
    while (i-j >= 1) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        j = j + 1;
        i = i - 1;
        // >>> Infill Assert <<<
    }  
    return 0;
}
