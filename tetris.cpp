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
Picture pausemenu;
Picture startmenu;
Picture temp;

colour (grid)[10][20] = {};
//bg size 516 × 637
int main() {

    SetTraceLogLevel(LOG_ERROR);

    srand(time(0));
    int i = 0, j = 0, k = 0;
    int speed = 10;
    int fps = 128;
    int score = 0;
    bool gameover = false;
    bool pause = false;
    bool start = true;
    
    int highscore = 0;
    //----------------------------------------------------------
    ifstream fin("TetrisHighscore.txt");
    fin >> highscore;
    fin.close();
    //----------------------------------------------------------
    InitAudioDevice();
    Sound move_piece = LoadSound("Sounds/Tetris (GB) (18)-move_piece.wav");
    Sound game_over = LoadSound("Sounds/Tetris (GB) (25)-game_over.wav");
    Sound rotate_piece = LoadSound("Sounds/Tetris (GB) (19)-rotate_piece.wav");
    Sound piece_landed = LoadSound("Sounds/Tetris (GB) (27)-piece_landed.wav");


    if(!drawToPicture("tetrisbg.bmp",img)) {
        return 1;
    }
    if(!drawToPicture("tetrisbg.bmp",original_img)) {
        return 1;
    }
    if(!drawToPicture("startmenu.bmp", startmenu)) {
        return 1;
    }
    if (!drawToPicture("pausemenu.bmp", pausemenu)) {
        return 1;
    }
    temp = img;
    img = startmenu;

    

    shape_STR current, next;

    cout << "Q: quit\n";
    cout << "Left and Right arrow for Movement\n";
    cout << "Up arrow to rotate\n";
    cout << "Down arrow for Hard Drop\n";
    cout << "Space to pause\n";
    cout << "Enter to restart\n";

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
            UnloadSound(move_piece);
            UnloadSound(game_over);
            UnloadSound(rotate_piece);
            UnloadSound(piece_landed);
            CloseAudioDevice();

            close_display();   // display() returns false next time, so the loop ends
        }
        if (is_key_down(257) || (start && is_mouse_left_pressed() && GetMousePosition().x > 39 && GetMousePosition().x < 551 && GetMousePosition().y > 220 && GetMousePosition().y < 390) || (gameover && is_mouse_left_pressed() && GetMousePosition().x > 29 && GetMousePosition().x < 370 && GetMousePosition().y > 199 && GetMousePosition().y < 492)) { //Enter
            if (start) start = !start;
            gameover = false;
            img = original_img;
            drawBGgrid(img, grid);
            next = generateNextShape(img, grid);
            current = next;
            next = generateNextShape(img, grid);
            score = 0;
        }
        if (is_key_pressed(32) || (pause && is_mouse_left_pressed() && GetMousePosition().x > 25 && GetMousePosition().x < 551 && GetMousePosition().y > 200 && GetMousePosition().y < 320)) { //space bar
            if (pause) {
                img = temp;
            }
            if (!pause) {
                temp = img;
                img = pausemenu;
            }
            pause = !pause;
        }
        if (pause && is_mouse_left_pressed() && GetMousePosition().x > 25 && GetMousePosition().x < 551 && GetMousePosition().y > 320 && GetMousePosition().y < 435) {
            img = startmenu;
            start = true;
            pause = false;
        }
        if (!pause && !start) {
            if (!gameover && is_key_pressed(262)) {
                GoRight(img, grid, current); //right arrow
                PlaySound(move_piece);
            }
            if (!gameover && is_key_pressed(263)) {
                GoLeft(img,grid,current); //left arrow
                PlaySound(move_piece);
            }
            if (!gameover && is_key_pressed(265)) {
                rotateTet(img, grid, current); //up arrow
                PlaySound(rotate_piece);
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
                    PlaySound(piece_landed);
                    if (!genShapeSpace(grid, current)) {
                        gameover = true;
                        PlaySound(game_over);
                        if (score > highscore) {
                            highscore = score;
                            TetrisScores(img, original_img, highscore, score);
                        }
                        cout << "\n\nGame over\n";
                        gameoverscreen(img);
                    }
                    else {
                        score += 10;
                    }
                    k += 1;
                }

            }
            if (i >= fps / 2) {
                i = 0;
                TetrisScores(img, original_img, highscore, score);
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
    }

    return 0;
}

//score at 390,260. size 40
/*
Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp myfuncs.cpp -o tetris_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/
