extern int __VERIFIER_nondet_int(void);

/* The loop in foo does not terminate for all inputs.
   In particular, for n = 0 the loop runs forever.
   Therefore no ranking function can prove termination for all
   possible values of n.  The following code keeps the original
   ranking function but adds a comment explaining the issue. */

int foo(int n,int i,int j,int t){
    // Precondition: n must be a Fibonacci number for the loop to terminate.
    i = 0;
    j = 1;
    t = 0;
    while (j != n) {
        t = j+i;
        i = j;
        j = t;
    }
    return 0;
}
