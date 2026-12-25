
/*
 * Date: 06/07/2015
 * Created by: Ton Chanh Le (chanhle@comp.nus.edu.sg)
 * Adapted from the example Bangalore_true-termination.c
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int x;
    int y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    if (y < 1) {
        // >>> Infill Define <<<
        // >>> Infill Define <<<
        while (x >= 0 && y > 0) {
            // >>> Infill Update Begin <<<
            // >>> Infill Update Begin <<<
            x = x - y;
            // >>> Infill Update End <<<
            // >>> Infill Assert <<<
            // >>> Infill Assert <<<
        }
    }
    return 0;
}
