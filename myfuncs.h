//Jayyhan Suleman BSCS26002

#ifndef MYFUNCS_H
#define MYFUNCS_H

#include "picture.h"

struct colour {
    int b;
    int g;
    int r;
};

bool drawToPicture(const char filename[], Picture &img);
void drawHorizontalLine (Picture &img, int posX, int posY, int length, int thickness, colour col);
void drawVerticalLine (Picture &img, int posX, int posY, int length, int thickness, colour col);


#endif