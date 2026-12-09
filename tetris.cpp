#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

Picture img;
const int ROWS = 20, COLS = 10, CELL = 30;
const int BOARD_X = 20, BOARD_Y = 20;
const int SCREEN_W = 520, SCREEN_H = 640;

void setPixel(Picture& img, int x, int y, int r, int g, int b) {
    if (x >= 0 && x < img.W && y >= 0 && y < img.H) {
        img.pic[y][x][0] = r;
        img.pic[y][x][1] = g;
        img.pic[y][x][2] = b;
    }
}



void fillRect(Picture& img, int x, int y, int w, int h, int r, int g, int b) {
    for (int yy = y; yy < y + h; yy++)
        for (int xx = x; xx < x + w; xx++)
            setPixel(img, xx, yy, r, g, b);
}
void drawBlock(Picture& img, int x, int y, int type) {
    const int colors[7][3] = {
        {230,30,30}, {255,215,0}, {20,70,230}, {20,170,40},
        {255,130,0}, {255,80,170}, {0,160,160}
    };
    fillRect(img, x, y, CELL, CELL, 0, 0, 0);
    fillRect(img, x+1, y+1, CELL-2, CELL-2,
             colors[type % 7][0], colors[type % 7][1], colors[type % 7][2]);
}
void drawBoard(Picture& img, int board[ROWS][COLS]) {
    fillRect(img, BOARD_X, BOARD_Y, COLS*CELL, ROWS*CELL, 190,230,250);
    for (int r=0; r<ROWS; r++)
        for (int c=0; c<COLS; c++)
            if (board[r][c] != 0)
                drawBlock(img, BOARD_X+c*CELL, BOARD_Y+r*CELL, board[r][c]-1);
}

// VERSION 3: Added collision detection, left/right/down movement, and rotation.
// Next milestone: lock pieces, clear completed rows, and add automatic falling.
int board[ROWS][COLS] = {};
int shapes[2][4][4] = {
    {{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}},
    {{1,1,0,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}}
};
int activeShape[4][4];
int pieceType = 0, pieceRow = 0, pieceCol = 3;

void spawnPiece() {
    pieceType = rand()%2;
    for(int r=0;r<4;r++) for(int c=0;c<4;c++) activeShape[r][c]=shapes[pieceType][r][c];
    pieceRow=0; pieceCol=3;
}
bool fits(int row, int col, int shape[4][4]) {
    for(int r=0;r<4;r++) for(int c=0;c<4;c++) if(shape[r][c]) {
        int br=row+r, bc=col+c;
        if(bc<0 || bc>=COLS || br>=ROWS) return false;
        if(br>=0 && board[br][bc]!=0) return false;
    }
    return true;
}

void movePiece(int dx, int dy) {
    if(fits(pieceRow+dy, pieceCol+dx, activeShape)) {
        pieceRow+=dy; pieceCol+=dx;
    }
}


void rotatePiece() {
    int rotated[4][4] = {};
    for(int r=0;r<4;r++) for(int c=0;c<4;c++)
        rotated[c][3-r]=activeShape[r][c];
    if(fits(pieceRow,pieceCol,rotated))
        for(int r=0;r<4;r++) for(int c=0;c<4;c++) activeShape[r][c]=rotated[r][c];
}

void drawPiece(Picture& img) {
    for(int r=0;r<4;r++) for(int c=0;c<4;c++) if(activeShape[r][c])
        drawBlock(img,BOARD_X+(pieceCol+c)*CELL,BOARD_Y+(pieceRow+r)*CELL,pieceType);
}

int main() {
    img.W=SCREEN_W; img.H=SCREEN_H; srand((unsigned)time(0)); spawnPiece();
    while(display(img,60)) {
        if(is_key_pressed(263)) movePiece(-1,0);
        if(is_key_pressed(262)) movePiece(1,0);
        if(is_key_pressed(264)) movePiece(0,1);
        if(is_key_pressed(265)) rotatePiece();
        fillRect(img,0,0,SCREEN_W,SCREEN_H,135,206,235);
        drawBoard(img,board); drawPiece(img);
    }
    close_display(); return 0;
}
