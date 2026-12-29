//Jayyhan Suleman BSCS26002
#include "myfuncs.h"
#include "picture.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <raylib.h>

using namespace std;


int g = 1, b = 2, r = 0;


bool drawToPicture(const char filename[], Picture &img) {
    char data_header[54];
    char padding[] = { 0,0,0 };
    int row_padding, pixel_offset;
    int R, C; 
    int r, c = 0;
    int i = 0;
    fstream fin;
    fin.open(filename, ios::in | ios::binary);

    if (!fin) {
        cout << "Background Error: Unable to open file\n";
        return false;
    }
    else {
        fin.read(data_header, 54);
        if (fin.gcount() < 54) {
            cout << "Background Error: header cant be read" << endl;
            return false;
        }
        else {
            C = *((int*)&data_header[18]);            // width  (bytes 18-21)
            R = *((int*)&data_header[22]);            // height (bytes 22-25)
            img.H = R;
            img.W = C;

            pixel_offset = *((int*)&data_header[10]); // where pixel data starts
            fin.seekg(pixel_offset, ios::beg);
            row_padding = 0;
            if ((C * 3) % 4 != 0) row_padding = 4 - ((C * 3) % 4);
            r = R - 1;
            while (r >= 0) {
                while (c < C) {
                    while (i < 3) {
                        fin.read((char*)&img.pic[r][c][i], 1);
                        if (!fin) {                             
                            cout << "Background Error: cant read pixel data\n";
                            fin.close();
                            return false;
                        }
                        i += 1;
                    }
                    c += 1;
                    i = 0;
                }
                if (row_padding > 0) {
                    fin.read(padding, row_padding);
                }
                r -= 1;
                c = 0;
            }
        }
    }
    fin.close();
    return true;
}

void drawHorizontalLine (Picture &img, int posX, int posY, int length, int thickness, colour col) {
    //check if valid
    if (posX >=0 && posX < img.W && posY < img.H && posY >= 0) {
        int i;
        int n = 0;
        while (n < thickness && (posY - n > 0)) {
            i = 0;
            while (i < length && (i + posX) < img.W) {
                img.pic[posY - n][i + posX][b] = col.b;
                img.pic[posY - n][i + posX][g] = col.g;
                img.pic[posY - n][i + posX][r] = col.r;
                i += 1;
            }
            n += 1;
        }
    }
}

void drawVerticalLine (Picture &img, int posX, int posY, int length, int thickness, colour col) {
    //check if valid
    if (posX >=0 && posX < img.W && posY < img.H && posY >= 0) {
        int i;
        int n = 0;
        while (n < thickness && (n + posX) < img.W) {
            i = 0;
            while (i < length && (posY - i) > 0) {
                img.pic[posY - i][n + posX][b] = col.b;
                img.pic[posY - i][n + posX][g] = col.g;
                img.pic[posY - i][n + posX][r] = col.r;
                i += 1;
            }
            n += 1;
        }
    }
}

void drawNumbers(Picture &img, int posX, int posY, int fontsize, colour col, int num) {
    // draw 0
    int length = 5*fontsize, thickness_H = 3, thickness_V = 1*fontsize;
    thickness_H *= fontsize*0.2;
    if (thickness_H <1) {
        thickness_H = 1;
    }
    if (num == 0) {
        drawHorizontalLine(img, posX, posY, (length)+(thickness_V), thickness_H, col);
        drawHorizontalLine(img, posX, posY + length, length, thickness_H, col);
        drawVerticalLine(img, posX, posY + length, length, thickness_V, col);
        drawVerticalLine(img, posX + length, posY + length, length, thickness_V, col);
    }
    else if (num == 1) {
        drawVerticalLine(img, posX + length, posY + length, length, thickness_V, col);
    }
    else if (num == 2) {
        drawHorizontalLine(img, posX, posY, (length)+(thickness_V), thickness_H, col);
        drawHorizontalLine(img, posX, posY + length, length+(thickness_V), thickness_H, col);
        drawHorizontalLine(img, posX, posY + (length / 2), length, thickness_H, col);
        drawVerticalLine(img, posX, posY + length, length / 2, thickness_V, col);
        drawVerticalLine(img, posX + length, posY + (length / 2), length / 2, thickness_V, col);
    }
    else if (num == 3) {
        drawHorizontalLine(img, posX, posY, (length)+(thickness_V), thickness_H, col);
        drawHorizontalLine(img, posX, posY + length, length+(thickness_V), thickness_H, col);
        drawHorizontalLine(img, posX, posY + (length / 2), length, thickness_H, col);
        drawVerticalLine(img, posX + length, posY + length, length, thickness_V, col);
    }
    else if (num == 4) {
        drawHorizontalLine(img, posX, posY + (length / 2), length, thickness_H, col);
        drawVerticalLine(img, posX + length, posY + length, length, thickness_V, col);
        drawVerticalLine(img, posX, (posY + (length / 2)), (length / 2), thickness_V, col);
    }
    else if (num == 5) {
        drawHorizontalLine(img, posX, posY, (length)+(thickness_V), thickness_H, col);
        drawHorizontalLine(img, posX, posY + length, length+(thickness_V), thickness_H, col);
        drawHorizontalLine(img, posX, posY + (length / 2), length+(thickness_V), thickness_H, col);

        drawVerticalLine(img, posX, posY + (length / 2), length / 2, thickness_V, col);
        drawVerticalLine(img, posX + length, posY + length, length / 2, thickness_V, col);
    }
    else if (num == 6) {
        drawHorizontalLine(img, posX, posY, (length)+(thickness_V), thickness_H, col);
        drawHorizontalLine(img, posX, posY + length, length+(thickness_V), thickness_H, col);
        drawHorizontalLine(img, posX, posY + (length / 2), length+(thickness_V), thickness_H, col);

        drawVerticalLine(img, posX, posY + length, length, thickness_V, col);
        drawVerticalLine(img, posX + length, posY + length, length / 2, thickness_V, col);
    }
    else if (num == 7) {
        drawVerticalLine(img, posX + length, posY + length, length, thickness_V, col);
        drawHorizontalLine(img, posX, posY, (length)+(thickness_V), thickness_H, col);
    }
    else if (num == 8) {
        drawHorizontalLine(img, posX, posY, (length)+(thickness_V), thickness_H, col);
        drawHorizontalLine(img, posX, posY + length, length, thickness_H, col);
        drawVerticalLine(img, posX, posY + length, length, thickness_V, col);
        drawVerticalLine(img, posX + length, posY + length, length, thickness_V, col);
        drawHorizontalLine(img, posX, posY + (length / 2), length, thickness_H, col);
    }
    else if (num == 9) {
        drawHorizontalLine(img, posX, posY, (length)+(thickness_V), thickness_H, col);
        drawHorizontalLine(img, posX, posY + length, length+(thickness_V), thickness_H, col);
        drawHorizontalLine(img, posX, posY + (length / 2), length+(thickness_V), thickness_H, col);
        drawVerticalLine(img, posX + length, posY + (length / 2), length / 2, thickness_V, col);
        drawVerticalLine(img, posX, posY + (length / 2), length / 2, thickness_V, col);
        drawVerticalLine(img, posX + length, posY + length, length / 2, thickness_V, col);
    }
}

void drawMultiNumbersChar(Picture &img, int posX, int posY, int fontsize, colour col, char value[100]) {
    int num;
    int x = posX;
    int i = 0;
    while (i < 100) {
        num = value[i] - char('0');
        drawNumbers(img, x, posY, fontsize, col, num);
        x += 8*fontsize;
        i += 1;
    }
}
void drawMultiNumbersInt(Picture &img, int posX, int posY, int fontsize, colour col, int score) {
    char value[100] = {};
    int copy = score;
    int i = 0;
    while (copy > 9) {
        copy = (copy - (copy % 10)) / 10;
        i += 1;
    }
    copy = score;
    while (i >= 0) {
        value[i] = copy % 10 + '0';
        copy = (copy - (copy % 10)) / 10;
        i -= 1;
    }
    drawMultiNumbersChar(img, posX, posY, fontsize, col, value);
}

colour pickTetBlockColour() {
    int choice;
    choice = rand() % 7;
    if (choice == 0) {
        return my_lightCyan;
    }
    if (choice == 1) {
        return my_deepBlue;
    }
    if (choice == 2) {
        return my_goldenrod;
    }
    if (choice == 3) {
        return my_lemon;
    }
    if (choice == 4) {
        return my_limeGreen;
    }
    if (choice == 5) {
        return my_violet;
    }
    if (choice == 6) {
        return my_crimson;  
    }
    return my_black;
}

void drawTet(Picture &img, int box0, int box1, colour col, colour (&grid)[10][20]) {
    int firstBlock[]= {26,60};
    int x = firstBlock[0] + (box0*33);
    // cout << "x: ";
    // cin >> x;
    int xq = x - 3;
    int y = firstBlock[1] + (box1*33);
    // cout << "y: ";
    // cin >> y;
    int yq = y + 2;
    int l = 30;
    int lq = l - 5;
    int yw = y - lq;
    int xw = x + lq;
    int t = 3;
    drawHorizontalLine(img,x,y,lq,lq,col);

    drawHorizontalLine(img,xq,yq,l,t,my_black);
    drawHorizontalLine(img,xq,yw,l,t,my_black);

    drawVerticalLine(img,xq,yq,l,t,my_black);
    drawVerticalLine(img,xw,yq,l,t,my_black);

    if (!(box0 > 9 || box1 > 19)) grid[box0][box1] = col;
}

void drawBGgrid(Picture &img, colour (&grid)[10][20]) {
    int i = 0;
    int f = 0;
    while (i < 10) {
        f = 0;
        while (f < 20) {
            drawTet(img,i,f, my_chartreuse, grid);
            f += 1;
        }
        i += 1;
    }
}

void pickRandomShape(shape_STR &sha) {
    int shape;
    shape = rand() % 7;
    if (shape == 0) {
        sha.shape = 'I';
    }
    if (shape == 1) {
        sha.shape = 'O';
    }
    if (shape == 2) {
        sha.shape = 'J';
    }
    if (shape == 3) {
        sha.shape = 'L';
    }
    if (shape == 4) {
        sha.shape = 'T';
    }
    if (shape == 5) {
        sha.shape = 'S';
    }
    if (shape == 6) {
        sha.shape = 'Z';
    }
}
void pickRandomPos(shape_STR &shape) {
    shape.pos.y = 0;
    int w;
    w = 10 - shape.width;
    shape.pos.x = rand() % w;
}


void drawGrid(Picture &img, colour (&grid)[10][20]) {
    int i = 0;
    int f = 0;
    while (i < 10) {
        f = 0;
        while (f < 20) {
            drawTet(img,i,f, grid[i][f], grid);
            f += 1;
        }
        i += 1;
    }
}

void TetDown(colour (&grid)[10][20], int min) {
    int x = 0, y = min;
    while (x < 10) {
        while (y >= 0) {
            if (y != 0) {
                grid[x][y] = grid[x][y-1];
            }
            else {
                grid[x][y] = my_chartreuse;
            }
            y -= 1;
        }
        y = min;
        x += 1;
    }
}

void shapeDeets(shape_STR &shape) {
    if (shape.shape == 'I') {
        /*
        01.I {
                x
                x
                x
                x
        }
        */
        shape.bot_points = 1;
        shape.depth = 4;
        shape.width = 1;

        shape.All_pos[0] = {shape.pos.x,shape.pos.y};
        shape.All_pos[1] = {shape.pos.x,shape.pos.y + 1};
        shape.All_pos[2] = {shape.pos.x,shape.pos.y + 2};
        shape.All_pos[3] = {shape.pos.x,shape.pos.y + 3};

        shape.bot_pos[0].x = shape.pos.x;
        shape.bot_pos[0].y = shape.pos.y + 3;
    }
    else if (shape.shape == 'A') {
        /*
        02.A {
            x x x x
        }
        */

        shape.bot_points = 4;
        shape.depth = 1;
        shape.width = 4;

        shape.All_pos[0] = {shape.pos.x,shape.pos.y};
        shape.All_pos[1] = {shape.pos.x + 1,shape.pos.y};
        shape.All_pos[2] = {shape.pos.x + 2,shape.pos.y};
        shape.All_pos[3] = {shape.pos.x + 3,shape.pos.y};

        shape.bot_pos[0].x = shape.pos.x;
        shape.bot_pos[0].y = shape.pos.y;
        shape.bot_pos[1].x = shape.pos.x + 1;
        shape.bot_pos[1].y = shape.pos.y;
        shape.bot_pos[2].x = shape.pos.x + 2;
        shape.bot_pos[2].y = shape.pos.y;
        shape.bot_pos[3].x = shape.pos.x + 3;
        shape.bot_pos[3].y = shape.pos.y;
    }
    else if (shape.shape == 'O') {
        /*
        03.O {
            x x
            x x
        }
        */
        shape.bot_points = 2;
        shape.depth = 2;
        shape.width = 2;

        shape.All_pos[0] = {shape.pos.x,shape.pos.y};
        shape.All_pos[1] = {shape.pos.x,shape.pos.y + 1};
        shape.All_pos[2] = {shape.pos.x + 1,shape.pos.y};
        shape.All_pos[3] = {shape.pos.x + 1,shape.pos.y + 1};
        
        shape.bot_pos[0].x = shape.pos.x;
        shape.bot_pos[0].y = shape.pos.y + 1;
        shape.bot_pos[1].x = shape.pos.x + 1;
        shape.bot_pos[1].y = shape.pos.y + 1;
    }
    else if (shape.shape == 'J') {
        /*
        04.J {
              x
              x
            x x
        }
        */

        shape.bot_points = 2;
        shape.depth = 3;
        shape.width = 2;

        shape.All_pos[0] = {shape.pos.x + 1,shape.pos.y};
        shape.All_pos[1] = {shape.pos.x + 1,shape.pos.y + 1};
        shape.All_pos[2] = {shape.pos.x + 1,shape.pos.y + 2};
        shape.All_pos[3] = {shape.pos.x,shape.pos.y + 2};
        
        shape.bot_pos[0].x = shape.pos.x;
        shape.bot_pos[0].y = shape.pos.y + 2;
        shape.bot_pos[1].x = shape.pos.x + 1;
        shape.bot_pos[1].y = shape.pos.y + 2;
    }
    else if (shape.shape == 'B') {
        /*
        05.B {
            x
            x x x
        }
        */

        shape.bot_points = 3;
        shape.depth = 2;
        shape.width = 3;

        shape.All_pos[0] = {shape.pos.x,shape.pos.y};
        shape.All_pos[1] = {shape.pos.x,shape.pos.y + 1};
        shape.All_pos[2] = {shape.pos.x + 1,shape.pos.y + 1};
        shape.All_pos[3] = {shape.pos.x + 2,shape.pos.y + 1};
        
        shape.bot_pos[0].x = shape.pos.x;
        shape.bot_pos[0].y = shape.pos.y + 1;
        shape.bot_pos[1].x = shape.pos.x + 1;
        shape.bot_pos[1].y = shape.pos.y + 1;
        shape.bot_pos[2].x = shape.pos.x + 2;
        shape.bot_pos[2].y = shape.pos.y + 1;
    }
    else if (shape.shape == 'C') {
        /*
        06.C {
            x x
            x
            x
        }
        */

        shape.bot_points = 2;
        shape.depth = 3;
        shape.width = 2;

        shape.All_pos[0] = {shape.pos.x,shape.pos.y};
        shape.All_pos[1] = {shape.pos.x + 1,shape.pos.y};
        shape.All_pos[2] = {shape.pos.x,shape.pos.y  + 1};
        shape.All_pos[3] = {shape.pos.x,shape.pos.y + 2};

        shape.bot_pos[0].x = shape.pos.x;
        shape.bot_pos[0].y = shape.pos.y + 2;
        shape.bot_pos[1].x = shape.pos.x + 1;
        shape.bot_pos[1].y = shape.pos.y;
    }
    else if (shape.shape == 'D') {
        /*
        07.D {
            x x x
                x
        }
        */

        shape.bot_points = 3;
        shape.depth = 2;
        shape.width = 3;

        shape.All_pos[0] = {shape.pos.x,shape.pos.y};
        shape.All_pos[1] = {shape.pos.x + 1,shape.pos.y};
        shape.All_pos[2] = {shape.pos.x + 2,shape.pos.y};
        shape.All_pos[3] = {shape.pos.x + 2,shape.pos.y + 1};
        
        shape.bot_pos[0].x = shape.pos.x + 2;
        shape.bot_pos[0].y = shape.pos.y + 1;
        shape.bot_pos[1].x = shape.pos.x;
        shape.bot_pos[1].y = shape.pos.y;
        shape.bot_pos[2].x = shape.pos.x + 1;
        shape.bot_pos[2].y = shape.pos.y;
    }
    else if (shape.shape == 'L') {
        /*
        08.L {
            x
            x
            x x
        }
        */

        shape.bot_points = 2;
        shape.depth = 3;
        shape.width = 2;

        shape.All_pos[0] = {shape.pos.x,shape.pos.y};
        shape.All_pos[1] = {shape.pos.x,shape.pos.y + 1};
        shape.All_pos[2] = {shape.pos.x,shape.pos.y + 2};
        shape.All_pos[3] = {shape.pos.x + 1,shape.pos.y + 2};
        
        shape.bot_pos[0].x = shape.pos.x;
        shape.bot_pos[0].y = shape.pos.y + 2;
        shape.bot_pos[1].x = shape.pos.x + 1;
        shape.bot_pos[1].y = shape.pos.y + 2;
    }
    else if (shape.shape == 'E') {
        /*
        09.E {
            x x x
            x
        }
        */
        shape.bot_points = 3;
        shape.depth = 2;
        shape.width = 3;

        shape.All_pos[0] = {shape.pos.x,shape.pos.y};
        shape.All_pos[1] = {shape.pos.x + 1,shape.pos.y};
        shape.All_pos[2] = {shape.pos.x + 2,shape.pos.y};
        shape.All_pos[3] = {shape.pos.x,shape.pos.y + 1};
        
        shape.bot_pos[0].x = shape.pos.x;
        shape.bot_pos[0].y = shape.pos.y + 1;
        shape.bot_pos[1].x = shape.pos.x + 2;
        shape.bot_pos[1].y = shape.pos.y;
        shape.bot_pos[2].x = shape.pos.x + 1;
        shape.bot_pos[2].y = shape.pos.y;
    }
    else if (shape.shape == 'F') {
        /*
        10.F {
            x x
              x
              x
        }
        */

        shape.bot_points = 2;
        shape.depth = 3;
        shape.width = 2;

        shape.All_pos[0] = {shape.pos.x,shape.pos.y};
        shape.All_pos[1] = {shape.pos.x + 1,shape.pos.y};
        shape.All_pos[2] = {shape.pos.x + 1,shape.pos.y + 1};
        shape.All_pos[3] = {shape.pos.x + 1,shape.pos.y + 2};

        shape.bot_pos[0].x = shape.pos.x + 1;
        shape.bot_pos[0].y = shape.pos.y + 2;
        shape.bot_pos[1].x = shape.pos.x;
        shape.bot_pos[1].y = shape.pos.y;
    }
    else if  (shape.shape == 'G') {
        /*
        11.G {
                x
            x x x
        }
        */

        shape.bot_points = 3;
        shape.depth = 2;
        shape.width = 3;

        shape.All_pos[0] = {shape.pos.x + 2,shape.pos.y};
        shape.All_pos[1] = {shape.pos.x,shape.pos.y + 1};
        shape.All_pos[2] = {shape.pos.x + 1,shape.pos.y + 1};
        shape.All_pos[3] = {shape.pos.x + 2,shape.pos.y + 1};
        
        shape.bot_pos[0].x = shape.pos.x;
        shape.bot_pos[0].y = shape.pos.y + 1;
        shape.bot_pos[1].x = shape.pos.x + 1;
        shape.bot_pos[1].y = shape.pos.y + 1;
        shape.bot_pos[2].x = shape.pos.x + 2;
        shape.bot_pos[2].y = shape.pos.y + 1;
    }
    else if (shape.shape == 'T') {
        /*
        12.T {
            x x x
              x
        }
        */
        shape.bot_points = 3;
        shape.depth = 2;
        shape.width = 3;

        shape.All_pos[0] = {shape.pos.x,shape.pos.y};
        shape.All_pos[1] = {shape.pos.x + 1,shape.pos.y};
        shape.All_pos[2] = {shape.pos.x + 2,shape.pos.y};
        shape.All_pos[3] = {shape.pos.x + 1,shape.pos.y + 1};

        shape.bot_pos[0].x = shape.pos.x + 1;
        shape.bot_pos[0].y = shape.pos.y + 1;
        shape.bot_pos[1].x = shape.pos.x;
        shape.bot_pos[1].y = shape.pos.y;
        shape.bot_pos[2].x = shape.pos.x + 2;
        shape.bot_pos[2].y = shape.pos.y;
    }
    else if (shape.shape == 'H') {
        /*
        13.H {
              x
            x x
              x
        }
        */
        shape.bot_points = 2;
        shape.depth = 3;
        shape.width = 2;

        shape.All_pos[0] = {shape.pos.x,shape.pos.y + 1};
        shape.All_pos[1] = {shape.pos.x + 1,shape.pos.y};
        shape.All_pos[2] = {shape.pos.x + 1,shape.pos.y + 1};
        shape.All_pos[3] = {shape.pos.x + 1,shape.pos.y + 2};
        
        shape.bot_pos[0].x = shape.pos.x + 1;
        shape.bot_pos[0].y = shape.pos.y + 2;
        shape.bot_pos[1].x = shape.pos.x;
        shape.bot_pos[1].y = shape.pos.y + 1;
    }
    else if (shape.shape == 'K') {
        /*
        14.K {
              x
            x x x
        }
        */

        shape.bot_points = 3;
        shape.depth = 2;
        shape.width = 3;

        shape.All_pos[0] = {shape.pos.x + 1,shape.pos.y};
        shape.All_pos[1] = {shape.pos.x,shape.pos.y + 1};
        shape.All_pos[2] = {shape.pos.x + 1,shape.pos.y + 1};
        shape.All_pos[3] = {shape.pos.x + 2,shape.pos.y + 1};
        
        shape.bot_pos[0].x = shape.pos.x;
        shape.bot_pos[0].y = shape.pos.y + 1;
        shape.bot_pos[1].x = shape.pos.x + 1;
        shape.bot_pos[1].y = shape.pos.y + 1;
        shape.bot_pos[2].x = shape.pos.x + 2;
        shape.bot_pos[2].y = shape.pos.y + 1;
    }
    else if (shape.shape == 'M') {
        /*
        15.M {
            x
            x x
            x
        }
        */

        shape.bot_points = 2;
        shape.depth = 3;
        shape.width = 2;

        shape.All_pos[0] = {shape.pos.x,shape.pos.y};
        shape.All_pos[1] = {shape.pos.x,shape.pos.y + 1};
        shape.All_pos[2] = {shape.pos.x + 1,shape.pos.y + 1};
        shape.All_pos[3] = {shape.pos.x,shape.pos.y + 2};
        
        shape.bot_pos[0].x = shape.pos.x;
        shape.bot_pos[0].y = shape.pos.y + 2;
        shape.bot_pos[1].x = shape.pos.x + 1;
        shape.bot_pos[1].y = shape.pos.y + 1;
    }
    else if (shape.shape == 'Z') {
        /*
        16.Z {
            x x
              x x
        }
        */

        shape.bot_points = 3;
        shape.depth = 2;
        shape.width = 3;

        shape.All_pos[0] = {shape.pos.x,shape.pos.y};
        shape.All_pos[1] = {shape.pos.x + 1,shape.pos.y};
        shape.All_pos[2] = {shape.pos.x + 1,shape.pos.y + 1};
        shape.All_pos[3] = {shape.pos.x + 2,shape.pos.y + 1};
        
        shape.bot_pos[0].x = shape.pos.x + 1;
        shape.bot_pos[0].y = shape.pos.y + 1;
        shape.bot_pos[1].x = shape.pos.x + 2;
        shape.bot_pos[1].y = shape.pos.y + 1;
        shape.bot_pos[2].x = shape.pos.x;
        shape.bot_pos[2].y = shape.pos.y;
    }
    else if (shape.shape == 'N') {
        /*
        17.N {
              x
            x x
            x
        }
        */

        shape.bot_points = 2;
        shape.depth = 3;
        shape.width = 2;

        shape.All_pos[0] = {shape.pos.x + 1,shape.pos.y};
        shape.All_pos[1] = {shape.pos.x,shape.pos.y + 1};
        shape.All_pos[2] = {shape.pos.x + 1,shape.pos.y + 1};
        shape.All_pos[3] = {shape.pos.x,shape.pos.y + 2};
        
        shape.bot_pos[0].x = shape.pos.x;
        shape.bot_pos[0].y = shape.pos.y + 2;
        shape.bot_pos[1].x = shape.pos.x + 1;
        shape.bot_pos[1].y = shape.pos.y + 1;
    }
    else if (shape.shape == 'S') {
        /*
        18.S {
              x x
            x x
        }
        */
        
        shape.bot_points = 3;
        shape.depth = 2;
        shape.width = 3;

        shape.All_pos[0] = {shape.pos.x + 1,shape.pos.y};
        shape.All_pos[1] = {shape.pos.x + 2,shape.pos.y};
        shape.All_pos[2] = {shape.pos.x,shape.pos.y + 1};
        shape.All_pos[3] = {shape.pos.x + 1,shape.pos.y + 1};
        
        shape.bot_pos[0].x = shape.pos.x;
        shape.bot_pos[0].y = shape.pos.y + 1;
        shape.bot_pos[1].x = shape.pos.x + 1;
        shape.bot_pos[1].y = shape.pos.y + 1;
        shape.bot_pos[2].x = shape.pos.x + 2;
        shape.bot_pos[2].y = shape.pos.y;
    }
    else if (shape.shape == 'P') {
        /*
        19.P {
            x
            x x
              x
        }
        */

        shape.bot_points = 2;
        shape.depth = 3;
        shape.width = 2;

        shape.All_pos[0] = {shape.pos.x,shape.pos.y};
        shape.All_pos[1] = {shape.pos.x,shape.pos.y + 1};
        shape.All_pos[2] = {shape.pos.x + 1,shape.pos.y + 1};
        shape.All_pos[3] = {shape.pos.x + 1,shape.pos.y + 2};

        shape.bot_pos[0].x = shape.pos.x + 1;
        shape.bot_pos[0].y = shape.pos.y + 2;
        shape.bot_pos[1].x = shape.pos.x;
        shape.bot_pos[1].y = shape.pos.y + 1;
    }
}

void drawTetShapes(Picture &img, shape_STR shape, colour (&grid)[10][20]) {
    drawTet(img,shape.All_pos[0].x,shape.All_pos[0].y,shape.shape_col,grid);
    drawTet(img,shape.All_pos[1].x,shape.All_pos[1].y,shape.shape_col,grid);
    drawTet(img,shape.All_pos[2].x,shape.All_pos[2].y,shape.shape_col,grid);
    drawTet(img,shape.All_pos[3].x,shape.All_pos[3].y,shape.shape_col,grid);
}

shape_STR generateNextShape(Picture &img, colour (&grid)[10][20]) {
    shape_STR next;
    int i = 11, j = 16;
    pickRandomShape(next);
    next.pos = {i,j};
    next.shape_col = pickTetBlockColour();
    shapeDeets(next);
    
    while (i < 16) {
        while (j < 20) {
            drawTet(img, i, j, my_chartreuse, grid);
            j += 1;
        }
        j = 16;
        i += 1;
    }
    i = 0;
    while (i < 4) {
        drawTet(img, next.All_pos[i].x, next.All_pos[i].y, next.shape_col, grid);
        i += 1;
    }


    pickRandomPos(next);
    shapeDeets(next);
    return next;
}
bool genShapeSpace(colour (&grid)[10][20], shape_STR next) {
    bool clear = true;
    int i = 0;
    while (i < 4) {
        if (grid[next.All_pos[i].x][next.All_pos[i].y].g != my_chartreuse.g || 
            grid[next.All_pos[i].x][next.All_pos[i].y].b != my_chartreuse.b || 
            grid[next.All_pos[i].x][next.All_pos[i].y].r != my_chartreuse.r) {
                //the pos is NOT EQUAL TO CHARTREUSE so
                clear = false;
            }
        i += 1;
    }
    return clear;
}

bool TetShapeDown(Picture &img, colour (&grid)[10][20], shape_STR &shape) {
    int i = 0;
    bool clear = true;
    while (i < shape.bot_points) {
        if (shape.bot_pos[0].y > 18 || !(grid[shape.bot_pos[i].x][shape.bot_pos[i].y + 1].g == my_chartreuse.g
            && grid[shape.bot_pos[i].x][shape.bot_pos[i].y + 1].b == my_chartreuse.b
            && grid[shape.bot_pos[i].x][shape.bot_pos[i].y + 1].r == my_chartreuse.r)) 
            {
                clear = false;
            }
        i += 1;
    }
    if (clear) {
        shape_STR clar = shape;
        clar.shape_col = my_chartreuse;
        drawTetShapes(img, clar, grid);
        shape.pos.y += 1;
        shapeDeets(shape);
        drawTetShapes(img, shape, grid);
    }
    return clear;
}

void GoRight(Picture &img, colour (&grid)[10][20], shape_STR &shape) {
    if (shape.pos.x + shape.width <= 9) {
        int i = 0;
        bool clear = true;
        while (i < shape.depth) {
            if (!(grid[shape.pos.x + shape.width][shape.pos.y + i].g == my_chartreuse.g
            && grid[shape.pos.x + shape.width][shape.pos.y + i].b == my_chartreuse.b
            && grid[shape.pos.x + shape.width][shape.pos.y + i].r == my_chartreuse.r)) {
                clear = false;
            }
            i += 1;
        }
        if (clear) {
            shape_STR clar = shape;
            clar.shape_col = my_chartreuse;
            drawTetShapes(img, clar, grid);
            shape.pos.x += 1;
            shapeDeets(shape);
            drawTetShapes(img, shape, grid);
        }
    }
}
void GoLeft(Picture &img, colour (&grid)[10][20], shape_STR &shape) {
    if (shape.pos.x > 0) {
        int i = 0;
        bool clear = true;
        while (i < shape.depth) {
            if (!(grid[shape.pos.x - 1][shape.pos.y + i].g == my_chartreuse.g
            && grid[shape.pos.x - 1][shape.pos.y + i].b == my_chartreuse.b
            && grid[shape.pos.x - 1][shape.pos.y + i].r == my_chartreuse.r)) {
                clear = false;
            }
            i += 1;
        }
        if (clear) {
            shape_STR clar = shape;
            clar.shape_col = my_chartreuse;
            drawTetShapes(img, clar, grid);
            shape.pos.x -= 1;
            shapeDeets(shape);
            drawTetShapes(img, shape, grid);
        }
    }
}

void rotateTet(Picture &img, colour (&grid)[10][20], shape_STR &shape) {
    shape_STR rot;
    int i = 0;
    bool clear = true;
    shape_STR clar = shape;
    clar.shape_col = my_chartreuse;
    drawTetShapes(img, clar, grid);

    if (shape.shape == 'I') {
        rot.shape = 'A';
    }
    if (shape.shape == 'A') {
        rot.shape = 'I';
    }
    if (shape.shape == 'O') {
        rot.shape = 'O';
    }
    if (shape.shape == 'J') {
        rot.shape = 'B';
    }
    if (shape.shape == 'B') {
        rot.shape = 'C';
    }
    if (shape.shape == 'C') {
        rot.shape = 'D';
    }
    if (shape.shape == 'D') {
        rot.shape = 'J';
    }
    if (shape.shape == 'L') {
        rot.shape = 'E';
    }
    if (shape.shape == 'E') {
        rot.shape = 'F';
    }
    if (shape.shape == 'F') {
        rot.shape = 'G';
    }
    if (shape.shape == 'G') {
        rot.shape = 'L';
    }
    if (shape.shape == 'T') {
        rot.shape = 'H';
    }
    if (shape.shape == 'H') {
        rot.shape = 'K';
    }
    if (shape.shape == 'K') {
        rot.shape = 'M';
    }
    if (shape.shape == 'M') {
        rot.shape = 'T';
    }
    if (shape.shape == 'Z') {
        rot.shape = 'N';
    }
    if (shape.shape == 'N') {
        rot.shape = 'Z';
    }
    if (shape.shape == 'S') {
        rot.shape = 'P';
    }
    if (shape.shape == 'P') {
        rot.shape = 'S';
    }

    rot.pos = shape.pos;
    rot.shape_col = shape.shape_col;
    shapeDeets(rot);
    while (i < 4) {
        if (!(grid[rot.All_pos[i].x][rot.All_pos[i].y].g == my_chartreuse.g && 
        grid[rot.All_pos[i].x][rot.All_pos[i].y].b == my_chartreuse.b && 
        grid[rot.All_pos[i].x][rot.All_pos[i].y].r == my_chartreuse.r)) {
            clear = false;
        }
        i += 1;
    }
    i = 0;
    while (i < 4) {
        if (rot.All_pos[i].x > 9 || rot.All_pos[i].x < 0) {
            clear = false;
        }
        if (rot.All_pos[i].y > 19 || rot.All_pos[i].y < 0) {
            clear = false;
        }
        i += 1;
    }
    if (clear == true) {
        shape = rot;
    }
    drawTetShapes(img, shape, grid);

}

int lineclear(colour (&grid)[10][20]) {
    Sound line_clear = LoadSound("Sounds/Tetris (GB) (21)-line_clear.wav");
    int i = 0;
    int k = 0;
    int score; //per lineclear. 1x100. 2x300. 3x500
    int lineclears = 0;
    bool line = true;
    int tobeclearedd[20] = {};
    while (i < 20) {
        while (k < 10) {
            if (grid[k][i].b == my_chartreuse.b && 
                grid[k][i].g == my_chartreuse.g &&
                grid[k][i].r == my_chartreuse.r) {
                    line = false;
                }
            k += 1;
        }
        if (line) {
            tobeclearedd[lineclears] = i;
            lineclears += 1;
        }
        line = true;
        k = 0;
        i += 1;
    }
    int n = 0;
    while (n < lineclears) {
        while (k < 10) {
            grid[k][tobeclearedd[n]] = my_chartreuse;
            k += 1;
        }
        k = 0;
        n += 1;
    }
    n = 0;
    while (n < lineclears) {
        TetDown(grid, tobeclearedd[n]);
        n += 1;
    }

    if (lineclears == 1) score = 100;
    else if (lineclears == 2) score = 300;
    else if (lineclears == 3) score = 500;
    else if (lineclears < 1) score = 0;
    else score = 200 + (100*lineclears);

    if (lineclears > 0) PlaySound(line_clear);
    UnloadSound(line_clear);

    return score;
}

void TetrisScores(Picture &img,Picture original_img, int highscore, int score) {
    //highscore 388, 305, 5
    int x = 365; int y = 170;
    while (x < 565) {
        while (y < 510) {
            img.pic[y][x][r] = original_img.pic[y][x][r];
            img.pic[y][x][g] = original_img.pic[y][x][g];
            img.pic[y][x][b] = original_img.pic[y][x][b];
            y += 1;
        }
        y = 0;
        x += 1;
    }
    // 367,170 to 565, 507
    drawMultiNumbersInt(img, 388, 305, 5, my_darkgreen, highscore);
    drawMultiNumbersInt(img, 388, 460, 5, my_darkgreen, score);
}

void gameoverscreen(Picture &img) {
    Picture go;
    drawToPicture("gameover.bmp", go);
    int x = 0, y = 0;
    while (x < go.W) {
        while (y < go.H) {
            img.pic[y + 200][x + 30][r] = go.pic[y][x][r];
            img.pic[y + 200][x + 30][g] = go.pic[y][x][g];
            img.pic[y + 200][x + 30][b] = go.pic[y][x][b];
            y += 1;
        }
        y = 0;
        x += 1;
    }
}