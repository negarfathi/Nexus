
/*
 * Program used in the experimental evaluation of the following papers.
 * 2008ESOP - Chawdhary,Cook,Gulwani,Sagiv,Yang - Ranking Abstractions
 * 2010SAS - Alias,Darte,Feautrier,Gonnord, Multi-dimensional Rankings, Program 
 *           Termination, and Complexity Bounds of Flowchart Programs
 *
 * Date: 2014
 * Author: Caterina Urban
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, z;
    x = 12;
    y = 0;
    z = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    while (z > 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = x + 1;
        y = y - 1;
        z = z - 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
