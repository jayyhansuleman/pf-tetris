//Jayyhan Suleman BSCS26002

#include "picture.h"
#include "helper.h"
#include "myfuncs.h"
#include <iostream>
#include <raylib.h>
using namespace std;



Picture img; // Draw everything into this Picture and display() will show it in a window.
Picture original_img;
//bg size 516 × 637
int main() {
    img.W = 516;
    img.H = 637;
    original_img.W = img.W;
    original_img.H = img.H;
    drawToPicture("tetrisbg.bmp",img);
    drawToPicture("tetrisbg.bmp",original_img);
    cout << "Q: quit\n";
    drawHorizontalLine(img, 390, 260, 100, 40, {0,0,0});
    while (display(img, 1)) {
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }
        // cout << "{" <<GetMousePosition().x << ", " <<GetMousePosition().y <<"}\n";
        // BeginDrawing();
        //     DrawText("jey", 390, 260, 40, DARKGRAY);
        // EndDrawing();

    }

    return 0;
}

//score at 390,260. size 40
/*
Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp myfuncs.cpp -o tet -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/
