
extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int up;
    i = __VERIFIER_nondet_int();
    up = 0;

    /* The loop below never terminates: i oscillates between 0 and 10
       while up toggles between 0 and 1.  Consequently, no ranking
       function can prove termination.  The following ranking function
       is therefore not valid for this program. */

    while (0 <= i && i <= 10) {

        if (i == 10) {
            up = 0;
        }
        if (i == 0) {
            up = 1;
        }
        if (up == 1) {
            i = i + 1;
        } else {
            i = i - 1;
        }


        /* The following assertion would fail on the counterexample
           where i goes from 0 to 1 and up goes from 0 to 1. */
    }

    return 0;
}
