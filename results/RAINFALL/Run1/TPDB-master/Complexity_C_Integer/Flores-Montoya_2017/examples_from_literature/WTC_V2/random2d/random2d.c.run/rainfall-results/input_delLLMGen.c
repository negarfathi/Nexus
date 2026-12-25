
int nondet();

int random2d(int N) {
    int x = 0;
    int y = 0;
    int i = 0;
    int r;


    while (i < N) {

        i = i + 1;
        r = nondet();
        if (r >= 0 && r <= 3) {
            if (r == 0) x = x + 1;
            else if (r == 1) x = x - 1;
            else if (r == 2) y = y + 1;
            else if (r == 3) y = y - 1;
        }

    }
    return 0;
}
