//Jayyhan Suleman BSCS26002

#ifndef MYFUNCS_H
#define MYFUNCS_H

#include "picture.h"
#include "my_colours.h"


bool drawToPicture(const char filename[], Picture &img);
void drawHorizontalLine (Picture &img, int posX, int posY, int length, int thickness, colour col);
void drawVerticalLine (Picture &img, int posX, int posY, int length, int thickness, colour col);
void drawNumbers(Picture &img, int posX, int posY, int fontsize, colour col, int num);
void drawMultiNumbers(Picture &img, int posX, int posY, int fontsize, colour col, int value);
//FIX ZEROES!!!!!!!!!!!!!!!!!!!

colour pickTetBlockColour();
void drawTet(Picture &img, int box0, int box1, colour col);
void drawBGgrid(Picture &img);
colour drawTetShape(Picture &img, const char shape);
char pickRandomShape();
#endif