#include <assert.h>
#include "BattleShip.h"
int main(void) {
    char board[GRID_SIZE][GRID_SIZE];
    init_board(board);
    assert(placeShip(board,0,0,5,'H','c'));
    assert(!placeShip(board,0,0,2,'V','d'));
    assert(!placeShip(board,-1,0,2,'H','d'));
    assert(!placeShip(board,9,9,2,'H','d'));
    Stats stats; init_stats(&stats);
    FILE *log=tmpfile(); assert(log);
    shoot(board,0,0,&stats,log,"Test");
    shoot(board,0,0,&stats,log,"Test");
    assert(stats.total_hits==1 && stats.total_shots==1);
    assert(board[0][0]=='*');
    fclose(log);
    return 0;
}
