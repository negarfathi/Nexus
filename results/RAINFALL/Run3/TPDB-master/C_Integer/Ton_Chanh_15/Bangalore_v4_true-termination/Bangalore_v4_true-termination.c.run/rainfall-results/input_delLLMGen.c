
/*
 * Date: 06/07/2015
 * Created by: Ton Chanh Le (chanhle@comp.nus.edu.sg)
 */


extern int __VERIFIER_nondet_int(void);

int main()
{
    int x;
    int y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    if (y > x) {
        // >>> Infill Define <<<
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        while (x >= 0) {
            // >>> Infill Update Begin <<<
            // >>> Infill Update End <<<
            x = x - y;
            // >>> Infill Assert <<<
        }
    }
    return 0;
}
