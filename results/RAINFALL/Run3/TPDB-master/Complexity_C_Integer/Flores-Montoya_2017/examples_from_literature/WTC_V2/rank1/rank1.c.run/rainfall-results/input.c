void rank1(int m)
{
    int y= 0;
    int x = m;
    int old_rank1, old_rank2;
    int new_rank1 = x;
    int new_rank2 = y;
    while(x>=0 && y>=0){
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        if(nondet()>0){
            while(y <= m && nondet()>0)
                y++;
            x--;
        }
        y--;
        new_rank1 = x;
        new_rank2 = y;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x>=0 && y>=0));
    }
}