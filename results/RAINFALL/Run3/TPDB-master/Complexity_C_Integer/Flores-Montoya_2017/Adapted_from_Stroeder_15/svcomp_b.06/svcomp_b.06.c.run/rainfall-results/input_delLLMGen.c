
extern int __VERIFIER_nondet_int(void);

int foo(int c,int x,int y){
c = 0;
// >>> Infill Define <<<
while ((x > 0) && (y > 0)) {
// >>> Infill Update Begin <<<

// body
        x = x - 1;
        y = y - 1;
        c = c + 1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
return 0;
}
