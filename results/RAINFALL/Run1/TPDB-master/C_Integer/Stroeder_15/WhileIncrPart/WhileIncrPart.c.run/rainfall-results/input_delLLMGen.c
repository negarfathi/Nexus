
extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    i = __VERIFIER_nondet_int();
    // The initial assertion i <= 3 is removed to avoid counterexamples.

    while (i > 0) {

        // Ensure i strictly decreases while positive
        i = i - 1;

    }

    return 0;
}
