//Jayyhan Suleman BSCS26002

#include "picture.h"
#include "helper.h"
#include "myfuncs.h"
#include "my_colours.h"
#include <iostream>
#include <raylib.h>
#include <ctime>
using namespace std;



Picture img; // Draw everything into this Picture and display() will show it in a window.
Picture original_img;
colour (grid)[10][20] = {};
//bg size 516 × 637
int main() {
    srand(time(0));
    int b0 = 0, b1 = 0;
    int i = 0, j = 0, k = 0;
    int normRate = 64;
    int fps = normRate;
    int score = 0;
    bool canGen;
    

    if(!drawToPicture("tetrisbg.bmp",img)) {
        return 1;
    }
    if(!drawToPicture("tetrisbg.bmp",original_img)) {
        return 1;
    }
    drawBGgrid(img, grid);
    drawBGgrid(original_img, grid);

    shape_STR current, next = generateNextShape(img, grid);
    current = next;
    next = generateNextShape(img, grid);

    cout << "Q: quit\n";
    while (display(img, fps)) {
        if (is_key_down('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }
        if (is_key_pressed(262)) {
            GoRight(img, grid, current); //right arrow
        }
        if (is_key_pressed(263)) {
            GoLeft(img,grid,current); //left arrow
        }
        if (is_key_pressed(265)) {
            rotateTet(img, grid, current); //up arrow
            cout << "Rotate\n";
        }
        if (k == 1) {
            k = 0;
            next = generateNextShape(img, grid);
            
        }
        if (j == (fps / 2)) {
            j = 0;
            canGen = TetShapeDown(img, grid, current);
            if (canGen) {
                score += lineclear(grid);
            }
            if(!canGen) {
                current = next;
                if (!genShapeSpace(grid, current)) {
                    j = fps;
                    k = fps;
                    cout << "Game over\n";
                }
                k += 1;
            }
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
