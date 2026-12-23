//Jayyhan Suleman BSCS26002

#include "picture.h"
#include "helper.h"
#include "myfuncs.h"
#include "my_colours.h"
#include <iostream>
#include <raylib.h>
using namespace std;



Picture img; // Draw everything into this Picture and display() will show it in a window.
Picture original_img;
colour (grid)[10][20] = {};
//bg size 516 × 637
int main() {
    int b0 = 0, b1 = 0;
    int i = 0, j = 0, k = 0;
    int normRate = 64;
    int fps = normRate;
    

    if(!drawToPicture("tetrisbg.bmp",img)) {
        return 1;
    }
    if(!drawToPicture("tetrisbg.bmp",original_img)) {
        return 1;
    }
    drawBGgrid(img, grid);
    drawBGgrid(original_img, grid);
    shape_STR current = generateNextShape(img, grid);
    cout << "Q: quit\n";
    while (display(img, fps)) {
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }
        if (k == 16) {
            k = 0;
            current = generateNextShape(img, grid);
        }
        if (j == (fps)) {
            j = 0;
            TetShapeDown(img, grid, current);
            k += 1;
        }
        if (i == fps / 2) {
            i = 0;
            drawTetShapes(img, current, grid);
            drawGrid(img, grid);
        }
        i += 1;
        j += 1;
    }

    return 0;
}

//score at 390,260. size 40
/*
Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp myfuncs.cpp -o tet -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/
