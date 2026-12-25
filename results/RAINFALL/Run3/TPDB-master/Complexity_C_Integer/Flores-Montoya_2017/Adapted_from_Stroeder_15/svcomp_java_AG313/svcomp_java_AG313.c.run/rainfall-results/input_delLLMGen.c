
extern int __VERIFIER_nondet_int(void);

int foo(int i,int x,int y){
    i = 0;
    if (x!=0) {
        // >>> Infill Define <<<
        // >>> Infill Define End <<< (not needed)
        while (x > 0 && y > 0) {
            // >>> Infill Update Begin <<<
            // >>> Infill Update Begin End <<< (not needed)
            i = i + 1;
            x = (x - 1)- (y - 1);
            // >>> Infill Update End <<<
            // >>> Infill Assert <<<
        }
    }
    return 0;
}
