//Jayyhan Suleman BSCS26002

#include "picture.h"
#include "helper.h"
#include "myfuncs.h"
#include "my_colours.h"
#include <iostream>
#include <raylib.h>
#include <ctime>
#include <fstream>
using namespace std;



Picture img; // Draw everything into this Picture and display() will show it in a window.
Picture original_img;
colour (grid)[10][20] = {};
//bg size 516 × 637
int main() {
    srand(time(0));
    int b0 = 0, b1 = 0;
    int i = 0, j = 0, k = 0;
    int speed = 10;
    int fps = 128;
    int score = 0;
    bool gameover = false;
    
    int highscore = 0;
    //----------------------------------------------------------
    ifstream fin("TetrisHighscore.txt");
    fin >> highscore;
    fin.close();
    //----------------------------------------------------------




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
            //----------------------------------------------------------
            if (score > highscore) {
                highscore = score;
            }
            ofstream fout("TetrisHighscore.txt");
            fout << highscore;
            fout.close();
            //----------------------------------------------------------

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
        }
        if (k == 1) {
            k = 0;
            next = generateNextShape(img, grid);
        }
        if (j >= speed) {
            j = 0;
            if(!TetShapeDown(img, grid, current)) {
                score += lineclear(grid);
                current = next;
                if (!genShapeSpace(grid, current)) {
                    gameover = true;
                    cout << "Game over\n";
                }
                k += 1;
            }
        }
        if (i >= fps / 2) {
            i = 0;
            drawTetShapes(img, current, grid);
            drawGrid(img, grid);
        }
        if (!gameover) {
            i += 1;
            j += 1;
        }
        if (is_key_down(264)) speed = fps / 8;
        else speed = fps / 2;
    }

    return 0;
}

//score at 390,260. size 40
/*
Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp myfuncs.cpp -o tet -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/
