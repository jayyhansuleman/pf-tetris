//Jayyhan Suleman BSCS26002

#ifndef MYFUNCS_H
#define MYFUNCS_H

#include "picture.h"
#include "my_colours.h"

struct coord {
    int x;
    int y;
};

struct shape_STR {
    char shape; // letter identifier of shape
    coord pos; //current position of shape
    colour shape_col; //shape colour
    int bot_points; //how many bottom points?
    coord bot_pos[4] = {}; //positions of bottom points
    int width; // x-wise length
    int depth; // y-wise length
    coord All_pos[4] = {}; //positions of all points
};

bool drawToPicture(const char filename[], Picture &img);

void drawHorizontalLine (Picture &img, int posX, int posY, int length, int thickness, colour col);
void drawVerticalLine (Picture &img, int posX, int posY, int length, int thickness, colour col);

void drawNumbers(Picture &img, int posX, int posY, int fontsize, colour col, int num);
void drawMultiNumbersChar(Picture &img, int posX, int posY, int fontsize, colour col, char value[100]);
void drawMultiNumbersInt(Picture &img, int posX, int posY, int fontsize, colour col, int score);

colour pickTetBlockColour();
void drawTet(Picture &img, int box0, int box1, colour col, colour (&grid)[10][20]);
void drawBGgrid(Picture &img, colour (&grid)[10][20]);

void pickRandomShape(shape_STR &sha);
void pickRandomPos(shape_STR &shape);

void drawGrid(Picture &img, colour (&grid)[10][20]);
bool TetDown(colour (&grid)[10][20]);

void shapeDeets(shape_STR &shape);
void drawTetShapes(Picture &img, shape_STR shape, colour (&grid)[10][20]);
shape_STR generateNextShape(Picture &img, colour (&grid)[10][20]);
bool genShapeSpace(colour (&grid)[10][20], shape_STR next);

bool TetShapeDown(Picture &img, colour (&grid)[10][20], shape_STR &shape);
void GoRight(Picture &img, colour (&grid)[10][20], shape_STR &shape);
void GoLeft(Picture &img, colour (&grid)[10][20], shape_STR &shape);

void rotateTet(Picture &img, colour (&grid)[10][20], shape_STR &shape);

int lineclear(colour (&grid)[10][20]);

void TetrisScores(Picture &img,Picture original_img, int highscore, int score);
void gameoverscreen(Picture &img);
#endif