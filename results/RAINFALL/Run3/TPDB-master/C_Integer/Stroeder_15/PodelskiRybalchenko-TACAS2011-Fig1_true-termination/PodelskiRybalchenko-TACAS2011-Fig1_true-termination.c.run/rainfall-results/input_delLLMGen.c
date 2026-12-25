
/*
 * Program from Fig.1 of
 * 2011TACAS - Podelski,Rybalchenko - Transition Invariants and Transition Predicate Abstraction for Program Termination
 *
 * Date: 2014
 * Author: Caterina Urban
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int y;
    y = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    while (y >= 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        y = y - 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
