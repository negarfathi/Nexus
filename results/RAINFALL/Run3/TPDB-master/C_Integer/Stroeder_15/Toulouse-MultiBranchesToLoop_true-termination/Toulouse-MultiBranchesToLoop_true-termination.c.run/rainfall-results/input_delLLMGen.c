
//#Termination
/*
 * Date: November 2013
 * Author: heizmann@informatik.uni-freiburg.de
 *
 * 
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int y;
    int z;
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    if (__VERIFIER_nondet_int() != 0) {
        x = 1;
    } else {
        x = -1;
    }
    if (x > 0) {
        x = x + 1;
    } else {
        x = x - 1;
    }
    if (x > 0) {
        x = x + 1;
    } else {
        x = x - 1;
    }
    if (x > 0) {
        x = x + 1;
    } else {
        x = x - 1;
    }
    if (x > 0) {
        x = x + 1;
    } else {
        x = x - 1;
    }
    if (x > 0) {
        x = x + 1;
    } else {
        x = x - 1;
    }
    if (x > 0) {
        x = x + 1;
    } else {
        x = x - 1;
    }
    if (x > 0) {
        x = x + 1;
    } else {
        x = x - 1;
    }
    if (x > 0) {
        x = x + 1;
    } else {
        x = x - 1;
    }
    // >>> Infill Define <<<
    while (y<100 && z<100) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        y = y+x;
        z = z-x;
        // >>> Infill Assert <<<
    }
    return 0;
}
