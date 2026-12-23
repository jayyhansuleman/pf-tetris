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
    const char shape; // letter identifier of shape
    coord pos; //current position of shape
    colour shape_col; //shape colour
    int bot_points; //how many bottom points?
    coord bot_pos[]; //positions of bottom points
};

bool drawToPicture(const char filename[], Picture &img);
void drawHorizontalLine (Picture &img, int posX, int posY, int length, int thickness, colour col);
void drawVerticalLine (Picture &img, int posX, int posY, int length, int thickness, colour col);
void drawNumbers(Picture &img, int posX, int posY, int fontsize, colour col, int num);
void drawMultiNumbers(Picture &img, int posX, int posY, int fontsize, colour col, int value);
//FIX ZEROES!!!!!!!!!!!!!!!!!!!

colour pickTetBlockColour();
void drawTet(Picture &img, int box0, int box1, colour col, colour (&grid)[10][20]);
void drawBGgrid(Picture &img, colour (&grid)[10][20]);
shape_STR drawTetShape(Picture &img, const char shape, colour (&grid)[10][20], int mode, int posX, int posY);
char pickRandomShape();

void drawGrid(Picture &img, colour (&grid)[10][20]);
bool TetDown(colour (&grid)[10][20]);
#endif