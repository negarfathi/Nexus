
extern int __VERIFIER_nondet_int(void);

int main() {
    int q, y;
    q = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();


    // Initial non‑negativity check for the ranking variable

    while (q > 0) {

        q = q - y;
        y = y + 1;


    }
    return 0;
}
