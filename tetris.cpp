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
//bg size 516 × 637
int main() {
    int b0 = 0, b1 = 0;
    int i = 0;

    if(!drawToPicture("tetrisbg.bmp",img)) {
        return 1;
    }
    if(!drawToPicture("tetrisbg.bmp",original_img)) {
        return 1;
    }
    drawBGgrid(img);
    drawBGgrid(original_img);
    cout << "Q: quit\n";
    while (display(img, 1)) {
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }
        // cout << "{" <<GetMousePosition().x << ", " <<GetMousePosition().y <<"}\n";
        // if (i == 32) {
        //     drawBGgrid(img);
        //     drawTet(img,b0,b1,pickTetBlockColour());
        //     if (b1 < 19) {
        //         b1 += 1;
        //     }
        //     else {
        //         b1 = 0;
        //         b0 += 1;
        //     }
        //     i = 0;
        // }
        // i += 1;
        drawBGgrid(img);
        drawTetShape(img, pickRandomShape());

    }

    return 0;
}

//score at 390,260. size 40
/*
Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp myfuncs.cpp -o tet -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/
