extern int __VERIFIER_nondet_int(void);

int foo(int choose,int life,int death,int temp){
    choose = 2;
    life = 13;
    death = 17;
    // >>> Infill Define <<<
    while (life < death) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        temp = death;
        death = life + 1;
        life = temp;
        
        if (choose < life || choose < death) {
            life = choose;
        }
        // >>> Infill Assert <<<
    }
    return 0;
}
