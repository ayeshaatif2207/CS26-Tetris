// Roll number: BSCS25110 Ayesha Atif 

#include "picture.h"
#include "helper.h"
#include <iostream>
#include <fstream>
#include <cstdlib>

#include <ctime>
using namespace std;

Picture img;
const int ROWS = 20;

const int COLS = 10;
const int CELL = 30;
const int BOARD_X = 20;
const int BOARD_Y = 20;
const int PANEL_X = 340;
const int PANEL_W = 160;
const int SCREEN_W = 520;
const int SCREEN_H = 640;
const int MENU = 0;
const int PLAYING = 1;

const int PAUSED = 2;
const int GAME_OVER = 3;
const int SPACE_KEY = 32;

const int ESC_KEY = 256;
const int ENTER_KEY = 257;
const int RIGHT_KEY = 262;
const int LEFT_KEY = 263;
const int DOWN_KEY = 264;
const int UP_KEY = 265;

int shapes[7][4][4] = {
    {
        {0, 0, 0, 0},
        {1, 1, 1, 1},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    {
        {1, 1, 0, 0},
        {1, 1, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    {
        {0, 1, 0, 0},
        {1, 1, 1, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    {
        {0, 1, 1, 0},
        {1, 1, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    {
        {1, 1, 0, 0},
        {0, 1, 1, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    {
        {1, 0, 0, 0},
        {1, 1, 1, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    {
        {0, 0, 1, 0},
        {1, 1, 1, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    }
};

int shapeSize[7] = {4, 2, 3, 3, 3, 3, 3};

int colors[8][3] = {
    {190, 230, 250},
    {230, 30, 30},
    {255, 215, 0},
    {20, 70, 230},
    {20, 170, 40},
    {255, 130, 0},
    {255, 80, 170},
    {0, 160, 160}
};

char font[36][7][6] = {
    {"01110", "10001", "10001", "11111", "10001", "10001", "10001"},
    {"11110", "10001", "10001", "11110", "10001", "10001", "11110"},
    {"01110", "10001", "10000", "10000", "10000", "10001", "01110"},
    {"11110", "10001", "10001", "10001", "10001", "10001", "11110"},
    {"11111", "10000", "10000", "11110", "10000", "10000", "11111"},
    {"11111", "10000", "10000", "11110", "10000", "10000", "10000"},
    {"01110", "10001", "10000", "10111", "10001", "10001", "01111"},
    {"10001", "10001", "10001", "11111", "10001", "10001", "10001"},
    {"01110", "00100", "00100", "00100", "00100", "00100", "01110"},
    {"00111", "00010", "00010", "00010", "00010", "10010", "01100"},
    {"10001", "10010", "10100", "11000", "10100", "10010", "10001"},
    {"10000", "10000", "10000", "10000", "10000", "10000", "11111"},
    {"10001", "11011", "10101", "10101", "10001", "10001", "10001"},
    {"10001", "10001", "11001", "10101", "10011", "10001", "10001"},
    {"01110", "10001", "10001", "10001", "10001", "10001", "01110"},
    {"11110", "10001", "10001", "11110", "10000", "10000", "10000"},
    {"01110", "10001", "10001", "10001", "10101", "10010", "01101"},
    {"11110", "10001", "10001", "11110", "10100", "10010", "10001"},
    {"01111", "10000", "10000", "01110", "00001", "00001", "11110"},
    {"11111", "00100", "00100", "00100", "00100", "00100", "00100"},
    {"10001", "10001", "10001", "10001", "10001", "10001", "01110"},
    {"10001", "10001", "10001", "10001", "10001", "01010", "00100"},
    {"10001", "10001", "10001", "10101", "10101", "10101", "01010"},
    {"10001", "10001", "01010", "00100", "01010", "10001", "10001"},
    {"10001", "10001", "01010", "00100", "00100", "00100", "00100"},
    {"11111", "00001", "00010", "00100", "01000", "10000", "11111"},
    {"01110", "10001", "10011", "10101", "11001", "10001", "01110"},
    {"00100", "01100", "00100", "00100", "00100", "00100", "01110"},
    {"01110", "10001", "00001", "00010", "00100", "01000", "11111"},
    {"11111", "00010", "00100", "00010", "00001", "10001", "01110"},
    {"00010", "00110", "01010", "10010", "11111", "00010", "00010"},
    {"11111", "10000", "11110", "00001", "00001", "10001", "01110"},
    {"00110", "01000", "10000", "11110", "10001", "10001", "01110"},
    {"11111", "00001", "00010", "00100", "01000", "01000", "01000"},
    {"01110", "10001", "10001", "01110", "10001", "10001", "01110"},
    {"01110", "10001", "10001", "01111", "00001", "00010", "01100"}
};

int board[ROWS][COLS];

int pieceShape[4][4];
int pieceType = 0;
int pieceSize = 0;
int pieceRow = 0;

int pieceCol = 0;

int nextType = 0;
bool used[7];
int usedCount = 7;

int score = 0;
int lines = 0;
int level = 1;
int startLevel = 1;
int highScore = 0;
bool newHighScore = false;
int gameState = MENU;
double lastFallTime = 0;
double nextMoveTime = 0;

void setPixel(Picture& img, int x, int y, int r, int g, int b) {
    if (x >= 0 && x < img.W && y >= 0 && y < img.H) {
        img.pic[y][x][0] = r;
        img.pic[y][x][1] = g;
        img.pic[y][x][2] = b;
    }
}

void fillRect(Picture& img, int x, int y, int w, int h, int r, int g, int b) {
    for (int yy = y; yy < y + h; yy++) {
        for (int xx = x; xx < x + w; xx++) {
            setPixel(img, xx, yy, r, g, b);
        }
    }
}

void darkenRect(Picture& img, int x, int y, int w, int h) {
    for (int yy = y; yy < y + h; yy++) {
        for (int xx = x; xx < x + w; xx++) {
            if (xx >= 0 && xx < img.W && yy >= 0 && yy < img.H) {
                img.pic[yy][xx][0] = img.pic[yy][xx][0] / 3;
                img.pic[yy][xx][1] = img.pic[yy][xx][1] / 3;
                img.pic[yy][xx][2] = img.pic[yy][xx][2] / 3;
            }
        }
    }
}

void drawBlock(Picture& img, int x, int y, int size, int type) {
    fillRect(img, x, y, size, size, 0, 0, 0);
    fillRect(img, x + 1, y + 1, size - 2, size - 2, colors[type][0], colors[type][1], colors[type][2]);
}

int getFontIndex(char letter) {
    if (letter >= 'A' && letter <= 'Z') {
        return letter - 'A';
    }

    if (letter >= '0' && letter <= '9') {
        return 26 + (letter - '0');
    }

    return -1;
}

void drawChar(Picture& img, int x, int y, char letter, int scale, int r, int g, int b) {
    int index = getFontIndex(letter);

    if (index == -1) {
        return;
    }

    for (int row = 0; row < 7; row++) {
        for (int col = 0; col < 5; col++) {
            if (font[index][row][col] == '1') {
                fillRect(img, x + col * scale, y + row * scale, scale, scale, r, g, b);
            }
        }
    }
}

int textLength(const char text[]) {
    int length = 0;

    while (text[length] != '\0') {
        length++;
    }

    return length;
}

int textWidth(const char text[], int scale) {
    return textLength(text) * 6 * scale - scale;
}

void drawText(Picture& img, int x, int y, const char text[], int scale, int r, int g, int b) {
    int length = textLength(text);
    for (int i = 0; i < length; i++) {
        drawChar(img, x + i * 6 * scale, y, text[i], scale, r, g, b);
    }
}

void drawTextCentered(Picture& img, int left, int width, int y, const char text[], int scale, int r, int g, int b) {
    int x = left + (width - textWidth(text, scale)) / 2;
    drawText(img, x, y, text, scale, r, g, b);
}

void numberToText(int number, char text[]) {
    char digits[12];

    int count = 0;
    if (number == 0) {
        digits[0] = '0';
        count = 1;
    }

    while (number > 0) {
        digits[count] = '0' + number % 10;
        number = number / 10;
        count++;
    }

    for (int i = 0; i < count; i++) {
        text[i] = digits[count - 1 - i];
    }

    text[count] = '\0';
}

void loadHighScore() {
    ifstream file("highscore.txt");

    if (file) {
        file >> highScore;
    }

    file.close();
}

void saveHighScore() {
    ofstream file("highscore.txt");
    file << highScore;

    file.close();
}

void checkHighScore() {
    if (score > highScore) {
        highScore = score;
        newHighScore = true;
        saveHighScore();
    }
}

void endGame() {
    gameState = GAME_OVER;
    checkHighScore();
}

bool pieceFits(int shape[4][4], int row, int col) {
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (shape[r][c] == 1) {
                int boardRow = row + r;
                int boardCol = col + c;

                if (boardCol < 0 || boardCol >= COLS || boardRow >= ROWS) {
                    return false;
                }

                if (boardRow >= 0 && board[boardRow][boardCol] != 0) {
                    return false;
                }
            }
        }
    }

    return true;
}

void loadPiece(int type) {
    pieceType = type;

    pieceSize = shapeSize[type];
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            pieceShape[r][c] = shapes[type][r][c];
        }
    }

    pieceRow = 0;

    pieceCol = (COLS - pieceSize) / 2;
}


int pickPiece() {
    if (usedCount == 7) {
        for (int i = 0; i < 7; i++) {
            used[i] = false;
        }

        usedCount = 0;
    }

    int type = rand() % 7;
    while (used[type]) {
        type = rand() % 7;
    }

    used[type] = true;
    usedCount++;
    return type;
}

void spawnPiece() {
    loadPiece(nextType);

    nextType = pickPiece();
    if (!pieceFits(pieceShape, pieceRow, pieceCol)) {
        endGame();
    }
}

void movePiece(int direction) {
    if (pieceFits(pieceShape, pieceRow, pieceCol + direction)) {
        pieceCol = pieceCol + direction;
    }
}

void rotatePiece() {
    int rotated[4][4];
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            rotated[r][c] = 0;
        }
    }

    for (int r = 0; r < pieceSize; r++) {
        for (int c = 0; c < pieceSize; c++) {
            rotated[c][pieceSize - 1 - r] = pieceShape[r][c];
        }
    }

    int shifts[5] = {0, -1, 1, -2, 2};
    for (int i = 0; i < 5; i++) {
        if (pieceFits(rotated, pieceRow, pieceCol + shifts[i])) {
            for (int r = 0; r < 4; r++) {
                for (int c = 0; c < 4; c++) {
                    pieceShape[r][c] = rotated[r][c];
                }
            }

            pieceCol = pieceCol + shifts[i];
            return;
        }
    }
}

void lockPiece() {
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (pieceShape[r][c] == 1) {
                int boardRow = pieceRow + r;
                int boardCol = pieceCol + c;
                if (boardRow < 0) {
                    endGame();
                } else {
                    board[boardRow][boardCol] = pieceType + 1;
                }
            }
        }
    }
}

void clearLines() {
    int cleared = 0;
    int row = ROWS - 1;
    while (row >= 0) {
        bool full = true;
        for (int c = 0; c < COLS; c++) {
            if (board[row][c] == 0) {
                full = false;
            }
        }

        if (full) {
            for (int r = row; r > 0; r--) {
                for (int c = 0; c < COLS; c++) {
                    board[r][c] = board[r - 1][c];
                }
            }

            for (int c = 0; c < COLS; c++) {
                board[0][c] = 0;
            }

            cleared++;
        } else {
            row--;
        }
    }

    if (cleared == 1) {
        score = score + 100 * level;
    }

    if (cleared == 2) {
        score = score + 300 * level;
    }

    if (cleared == 3) {
        score = score + 500 * level;
    }

    if (cleared == 4) {
        score = score + 800 * level;
    }

    lines = lines + cleared;
    level = startLevel + lines / 10;
}

void landPiece() {
    lockPiece();

    if (gameState == PLAYING) {
        clearLines();

        spawnPiece();
    }

    lastFallTime = get_time();
}

void hardDrop() {
    int dropped = 0;
    while (pieceFits(pieceShape, pieceRow + 1, pieceCol)) {
        pieceRow++;
        dropped++;
    }

    score = score + dropped * 2;
    landPiece();
}

double getFallDelay() {
    double delay = 0.8 - (level - 1) * 0.07;
    if (delay < 0.1) {
        delay = 0.1;
    }

    return delay;
}

void updateFalling() {
    double delay = getFallDelay();
    bool softDrop = is_key_down(DOWN_KEY);
    if (softDrop && delay > 0.05) {
        delay = 0.05;
    }

    if (get_time() - lastFallTime >= delay) {
        if (pieceFits(pieceShape, pieceRow + 1, pieceCol)) {
            pieceRow++;
            if (softDrop) {
                score++;
            }

            lastFallTime = get_time();
        } else {
            landPiece();
        }
    }
}

void handleSideways() {
    double now = get_time();
    if (is_key_pressed(LEFT_KEY)) {
        movePiece(-1);

        nextMoveTime = now + 0.18;
    } else if (is_key_pressed(RIGHT_KEY)) {
        movePiece(1);

        nextMoveTime = now + 0.18;
    } else if (is_key_down(LEFT_KEY) && now >= nextMoveTime) {
        movePiece(-1);
        nextMoveTime = now + 0.05;
    } else if (is_key_down(RIGHT_KEY) && now >= nextMoveTime) {
        movePiece(1);
        nextMoveTime = now + 0.05;
    }
}

void startGame() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            board[r][c] = 0;
        }
    }

    score = 0;
    lines = 0;

    level = startLevel;

    newHighScore = false;
    
    usedCount = 7;
    nextType = pickPiece();
    gameState = PLAYING;

    spawnPiece();

    lastFallTime = get_time();
}

void handleMenuInput() {
    if (is_key_pressed(UP_KEY) && startLevel < 10) {
        startLevel++;
    }

    if (is_key_pressed(DOWN_KEY) && startLevel > 1) {
        startLevel--;
    }

    if (is_key_pressed(ENTER_KEY)) {
        startGame();
    }
}

void handlePlayingInput() {
    if (is_key_pressed('P') || is_key_pressed(ESC_KEY)) {
        gameState = PAUSED;
        return;
    }

    if (is_key_pressed('R')) {
        checkHighScore();
        startGame();

        return;
    }

    handleSideways();
    if (is_key_pressed(UP_KEY) || is_key_pressed('X')) {
        rotatePiece();
    }

    if (is_key_pressed(SPACE_KEY)) {
        hardDrop();
        return;
    }

    updateFalling();
}

void handlePausedInput() {
    if (is_key_pressed('P') || is_key_pressed(ESC_KEY)) {
        gameState = PLAYING;
        lastFallTime = get_time();
    }

    if (is_key_pressed('R')) {
        checkHighScore();
        startGame();
    }
}

void handleGameOverInput() {
    if (is_key_pressed('R')) {
        startGame();
    }

    if (is_key_pressed(ENTER_KEY)) {
        gameState = MENU;
    }
}

void drawBoard(Picture& img) {
    fillRect(img, BOARD_X - 4, BOARD_Y - 4, COLS * CELL + 8, ROWS * CELL + 8, 30, 70, 140);
    fillRect(img, BOARD_X, BOARD_Y, COLS * CELL, ROWS * CELL, 190, 230, 250);
    for (int c = 1; c < COLS; c++) {
        fillRect(img, BOARD_X + c * CELL, BOARD_Y, 1, ROWS * CELL, 160, 210, 235);
    }

    for (int r = 1; r < ROWS; r++) {
        fillRect(img, BOARD_X, BOARD_Y + r * CELL, COLS * CELL, 1, 160, 210, 235);
    }

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (board[r][c] != 0) {
                drawBlock(img, BOARD_X + c * CELL, BOARD_Y + r * CELL, CELL, board[r][c]);
            }
        }
    }
}
// Shows where the piece will land if it is dropped straight down.
void drawGhostPiece(Picture& img) {
    int ghostRow = pieceRow;
    while (pieceFits(pieceShape, ghostRow + 1, pieceCol)) {
        ghostRow++;
    }

    int type = pieceType + 1;
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (pieceShape[r][c] == 1) {
                int x = BOARD_X + (pieceCol + c) * CELL;
                int y = BOARD_Y + (ghostRow + r) * CELL;
                fillRect(img, x + 2, y + 2, CELL - 3, CELL - 3, colors[type][0], colors[type][1], colors[type][2]);
                fillRect(img, x + 5, y + 5, CELL - 9, CELL - 9, 190, 230, 250);
            }
        }
    }
}


void drawCurrentPiece(Picture& img) {
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (pieceShape[r][c] == 1 && pieceRow + r >= 0) {
                int x = BOARD_X + (pieceCol + c) * CELL;

                int y = BOARD_Y + (pieceRow + r) * CELL;
                drawBlock(img, x, y, CELL, pieceType + 1);
            }
        }
    }
}

void drawNextPiece(Picture& img) {
    drawText(img, PANEL_X, 20, "NEXT", 3, 30, 60, 110);
    fillRect(img, PANEL_X, 50, PANEL_W, 110, 30, 70, 140);
    fillRect(img, PANEL_X + 2, 52, PANEL_W - 4, 106, 190, 230, 250);

    int minRow = 4;
    int maxRow = 0;
    int minCol = 4;
    int maxCol = 0;
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (shapes[nextType][r][c] == 1) {
                if (r < minRow) {
                    minRow = r;
                }

                if (r > maxRow) {
                    maxRow = r;
                }

                if (c < minCol) {
                    minCol = c;
                }

                if (c > maxCol) {
                    maxCol = c;
                }
            }
        }
    }

    int blockSize = 24;
    int width = (maxCol - minCol + 1) * blockSize;
    int height = (maxRow - minRow + 1) * blockSize;
    int startX = PANEL_X + (PANEL_W - width) / 2;
    int startY = 50 + (110 - height) / 2;
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (shapes[nextType][r][c] == 1) {
                int x = startX + (c - minCol) * blockSize;

                int y = startY + (r - minRow) * blockSize;

                drawBlock(img, x, y, blockSize, nextType + 1);
            }
        }
    }
}

void drawLabelAndNumber(Picture& img, int y, const char label[], int number) {
    char text[12];
    numberToText(number, text);

    drawText(img, PANEL_X, y, label, 3, 30, 60, 110);
    drawText(img, PANEL_X, y + 28, text, 3, 10, 20, 50);
}

void drawPanel(Picture& img) {
    drawNextPiece(img);
    drawLabelAndNumber(img, 185, "SCORE", score);
    drawLabelAndNumber(img, 250, "HIGH", highScore);
    drawLabelAndNumber(img, 315, "LEVEL", level);

    drawLabelAndNumber(img, 380, "LINES", lines);
    drawText(img, PANEL_X, 470, "ARROWS MOVE", 2, 40, 80, 130);
    drawText(img, PANEL_X, 490, "UP ROTATE", 2, 40, 80, 130);

    drawText(img, PANEL_X, 510, "DOWN FASTER", 2, 40, 80, 130);
    drawText(img, PANEL_X, 530, "SPACE DROP", 2, 40, 80, 130);
    drawText(img, PANEL_X, 550, "P PAUSE", 2, 40, 80, 130);

    drawText(img, PANEL_X, 570, "R RESTART", 2, 40, 80, 130);
    drawText(img, PANEL_X, 590, "Q QUIT", 2, 40, 80, 130);
}

void drawPausedScreen(Picture& img) {
    darkenRect(img, BOARD_X, BOARD_Y, COLS * CELL, ROWS * CELL);

    drawTextCentered(img, BOARD_X, COLS * CELL, 260, "PAUSED", 5, 255, 255, 255);
    drawTextCentered(img, BOARD_X, COLS * CELL, 320, "PRESS P", 2, 200, 200, 220);
    drawTextCentered(img, BOARD_X, COLS * CELL, 345, "TO CONTINUE", 2, 200, 200, 220);
}

void drawGameOverScreen(Picture& img) {
    char text[12];
    numberToText(score, text);
    darkenRect(img, BOARD_X, BOARD_Y, COLS * CELL, ROWS * CELL);
    drawTextCentered(img, BOARD_X, COLS * CELL, 210, "GAME OVER", 5, 230, 50, 50);
    drawTextCentered(img, BOARD_X, COLS * CELL, 280, "SCORE", 3, 180, 180, 200);

    drawTextCentered(img, BOARD_X, COLS * CELL, 310, text, 4, 255, 255, 255);
    if (newHighScore) {
        drawTextCentered(img, BOARD_X, COLS * CELL, 360, "NEW HIGH SCORE", 2, 240, 220, 0);
    }

    drawTextCentered(img, BOARD_X, COLS * CELL, 410, "R TO RESTART", 2, 200, 200, 220);

    drawTextCentered(img, BOARD_X, COLS * CELL, 435, "ENTER FOR MENU", 2, 200, 200, 220);
}

void drawMenu(Picture& img) {
    char levelText[12];
    char highText[12];
    drawTextCentered(img, 0, SCREEN_W, 80, "TETRIS", 9, 230, 30, 30);

    int blocksX = (SCREEN_W - 7 * 34) / 2;

    for (int i = 0; i < 7; i++) {
        drawBlock(img, blocksX + i * 34, 170, 30, i + 1);
    }

    drawTextCentered(img, 0, SCREEN_W, 260, "PRESS ENTER TO START", 3, 10, 20, 50);

    numberToText(startLevel, levelText);
    drawTextCentered(img, 0, SCREEN_W, 340, "START LEVEL", 3, 30, 60, 110);

    drawTextCentered(img, 0, SCREEN_W, 375, levelText, 5, 10, 20, 50);
    drawTextCentered(img, 0, SCREEN_W, 425, "UP AND DOWN TO CHANGE", 2, 40, 80, 130);
    numberToText(highScore, highText);
    drawTextCentered(img, 0, SCREEN_W, 490, "HIGH SCORE", 3, 30, 60, 110);
    drawTextCentered(img, 0, SCREEN_W, 525, highText, 4, 230, 30, 30);
    drawTextCentered(img, 0, SCREEN_W, 600, "Q TO QUIT", 2, 40, 80, 130);
}

void drawScreen(Picture& img) {
    fillRect(img, 0, 0, img.W, img.H, 135, 206, 235);
    if (gameState == MENU) {
        drawMenu(img);
        return;
    }

    drawBoard(img);
    if (gameState == PLAYING || gameState == PAUSED) {
        drawGhostPiece(img);
        drawCurrentPiece(img);
    }

    drawPanel(img);
    if (gameState == PAUSED) {
        drawPausedScreen(img);
    }

    if (gameState == GAME_OVER) {
        drawGameOverScreen(img);
    }
}

int main() {
    img.W = SCREEN_W;
    img.H = SCREEN_H;
    srand(time(0));

    loadHighScore();

    cout << "Tetris started. Press Q to quit.\n";
    while (display(img, 60)) {
        if (is_key_pressed('Q')) {
            checkHighScore();

            close_display();
        }

        if (gameState == MENU) {
            handleMenuInput();
        } else if (gameState == PLAYING) {
            handlePlayingInput();
        } else if (gameState == PAUSED) {
            handlePausedInput();
        } else if (gameState == GAME_OVER) {
            handleGameOverInput();
        }

        drawScreen(img);
    }
    checkHighScore();

    return 0;
}
