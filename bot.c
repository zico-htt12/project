#include "bot.h"

static void lineToDots(int r, int c, int *y1, int *x1, int *y2, int *x2){
    if(r%2==0){
        *y1=r/2; *x1=(c-1)/2;
        *y2=r/2; *x2=(c+1)/2;
    }
    else{
        *y1=(r-1)/2; *x1=c/2;
        *y2=(r+1)/2; *x2=c/2;
    }
}

int countSides(const Game *game, int y, int x){
    int sides=0;
    if(game->grid[y-1][x]!=' ') sides++;
    if(game->grid[y+1][x]!=' ') sides++;
    if(game->grid[y][x-1]!=' ') sides++;
    if(game->grid[y][x+1]!=' ') sides++;
    return sides;
}

static int maxSidesNextTo(const Game *game, int r, int c){
    int best=0;
    int s;
    if(r%2==0){
        if(r>0){ s=countSides(game, r-1, c); if(s>best) best=s; }
        if(r<ROWS-1){ s=countSides(game, r+1, c); if(s>best) best=s; }
    }
    else{
        if(c>0){ s=countSides(game, r, c-1); if(s>best) best=s; }
        if(c<COLS-1){ s=countSides(game, r, c+1); if(s>best) best=s; }
    }
    return best;
}

static int findCompletingLine(const Game *game, int *rOut, int *cOut){
    for(int r=0;r<ROWS;r++){
        for(int c=0;c<COLS;c++){
            if((r+c)%2==1 && game->grid[r][c]==' ' && maxSidesNextTo(game, r, c)==3){
                *rOut=r;
                *cOut=c;
                return 1;
            }
        }
    }
    return 0;
}

static int boxesGivenAway(const Game *game, int r, int c){
    Game copy=*game;
    int y1, x1, y2, x2;

    lineToDots(r, c, &y1, &x1, &y2, &x2);
    play(&copy, y1, x1, y2, x2);

    int before=copy.score1+copy.score2;
    int rr, cc;
    while(findCompletingLine(&copy, &rr, &cc)){
        lineToDots(rr, cc, &y1, &x1, &y2, &x2);
        play(&copy, y1, x1, y2, x2);
    }
    return (copy.score1+copy.score2)-before;
}

void botMove(Game *game, int *y1, int *x1, int *y2, int *x2){
    int r, c;

    if(findCompletingLine(game, &r, &c)){
        lineToDots(r, c, y1, x1, y2, x2);
        return;
    }

    int safeR[49], safeC[49];
    int nbSafe=0;
    for(r=0;r<ROWS;r++){
        for(c=0;c<COLS;c++){
            if((r+c)%2==1 && game->grid[r][c]==' ' && maxSidesNextTo(game, r, c)<=1){
                safeR[nbSafe]=r;
                safeC[nbSafe]=c;
                nbSafe++;
            }
        }
    }
    if(nbSafe>0){
        int k=rand()%nbSafe;
        lineToDots(safeR[k], safeC[k], y1, x1, y2, x2);
        return;
    }

    int bestR=-1, bestC=-1, bestGiven=TOTAL_BOXES+1;
    int ties=0;
    for(r=0;r<ROWS;r++){
        for(c=0;c<COLS;c++){
            if((r+c)%2==1 && game->grid[r][c]==' '){
                int given=boxesGivenAway(game, r, c);
                if(given<bestGiven){
                    bestGiven=given;
                    bestR=r;
                    bestC=c;
                    ties=1;
                }
                else if(given==bestGiven){
                    ties++;
                    if(rand()%ties==0){
                        bestR=r;
                        bestC=c;
                    }
                }
            }
        }
    }
    lineToDots(bestR, bestC, y1, x1, y2, x2);
}