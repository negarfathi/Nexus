int foo(int x,int y){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = x;
    int new_rank2 = y;
    // >>> Infill Define End <<<
    while (x >= 0 && y > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update Begin End <<<
        y = 1;
        while (x > y && y > 0) {
            y = 2*y;
        }
        x = x - 1;
        // >>> Infill Update End <<<
        new_rank1 = x;
        new_rank2 = y;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= 0 && y > 0));
        // >>> Infill Assert End <<<
    }
    return 0;
}
