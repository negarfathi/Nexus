
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    if (y <= x && y > 0) {
        while (x >= 0) {
            x = x - y;
        }
    }
    return 0;
}
