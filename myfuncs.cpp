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
    else {
        cout << "Invalid input.\n";
    }
}

void drawMultiNumbers(Picture &img, int posX, int posY, int fontsize, colour col, int value) {
    int num;
    int x = posX;
    int i = 0;
    while (value > 0) {
        num = value;
        i = 0;
        while (num > 9) {
            num = (num - (num % 10)) / 10;
            i += 1;
        }
        drawNumbers(img, x, posY, fontsize, col, num);
        x += 8*fontsize;
        while (i > 0) {
            num = num * 10;
            i -= 1;
        }
        value = value - num;
    }
}//FIX ZEROES!!!!!!!!!!!!!!!!!!!
//value leadinng zeroes disappear :(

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
    int firstBlock[]= {26,55};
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


    grid[box0][box1] = col;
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

bool TetDown(colour (&grid)[10][20]) {
    int x = 0, y = 18;
    bool didAnyFall = false;
    while (x < 10) {
        while (y >= 0) {
            if (!(grid[x][y].b == my_chartreuse.b && grid[x][y].g == my_chartreuse.g && grid[x][y].r == my_chartreuse.r)) {
                if (grid[x][y+1].b == my_chartreuse.b && grid[x][y+1].g == my_chartreuse.g && grid[x][y+1].r == my_chartreuse.r) {
                    grid[x][y+1].b = grid[x][y].b;
                    grid[x][y+1].g = grid[x][y].g;
                    grid[x][y+1].r = grid[x][y].r;

                    if (y != 0) {
                        grid[x][y].b = grid[x][y-1].b;
                        grid[x][y].g = grid[x][y-1].g;
                        grid[x][y].r = grid[x][y-1].r;
                    }
                    else {
                        grid[x][y].b = my_chartreuse.b; 
                        grid[x][y].g = my_chartreuse.g;
                        grid[x][y].r = my_chartreuse.r;
                    }
                    didAnyFall = true;
                }
            }
            // cout << y << endl;
            y -= 1;
        }
        y = 18;
        x += 1;
    }

    
    return didAnyFall;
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

        shape.bot_pos[0].x = shape.pos.x + 1;
        shape.bot_pos[0].y = shape.pos.y + 2;
        shape.bot_pos[1].x = shape.pos.x;
        shape.bot_pos[1].y = shape.pos.y + 1;
    }
}

shape_STR drawTetShapes(Picture &img, shape_STR shape, colour (&grid)[10][20]) {
    if (shape.shape == 'I') {
        /*
        01.I {
                x
                x
                x
                x
        }
        */
        drawTet(img,shape.pos.x,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x,shape.pos.y + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x,shape.pos.y + 2,shape.shape_col,grid);
        drawTet(img,shape.pos.x,shape.pos.y + 3,shape.shape_col,grid);
    }
    else if (shape.shape == 'A') {
        /*
        02.A {
            x x x x
        }
        */
        drawTet(img,shape.pos.x,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 2,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 3,shape.pos.y,shape.shape_col,grid);
    }
    else if (shape.shape == 'O') {
        /*
        03.O {
            x x
            x x
        }
        */
        drawTet(img,shape.pos.x,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x,shape.pos.y + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y + 1,shape.shape_col,grid);
    }
    else if (shape.shape == 'J') {
        /*
        04.J {
              x
              x
            x x
        }
        */
        drawTet(img,shape.pos.x + 1,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y + 2,shape.shape_col,grid);
        drawTet(img,shape.pos.x,shape.pos.y + 2,shape.shape_col,grid);
    }
    else if (shape.shape == 'B') {
        /*
        05.B {
            x
            x x x
        }
        */
        drawTet(img,shape.pos.x,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x,shape.pos.y + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 2,shape.pos.y + 1,shape.shape_col,grid);
    }
    else if (shape.shape == 'C') {
        /*
        06.C {
            x x
            x
            x
        }
        */
        drawTet(img,shape.pos.x,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x,shape.pos.y  + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x,shape.pos.y + 2,shape.shape_col,grid);
    }
    else if (shape.shape == 'D') {
        /*
        07.D {
            x x x
                x
        }
        */
        drawTet(img,shape.pos.x,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 2,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 2,shape.pos.y + 1,shape.shape_col,grid);
    }
    else if (shape.shape == 'L') {
        /*
        08.L {
            x
            x
            x x
        }
        */
        drawTet(img,shape.pos.x,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x,shape.pos.y + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x,shape.pos.y + 2,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y + 2,shape.shape_col,grid);
    }
    else if (shape.shape == 'E') {
        /*
        09.E {
            x x x
            x
        }
        */
        drawTet(img,shape.pos.x,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 2,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x,shape.pos.y + 1,shape.shape_col,grid);
    }
    else if (shape.shape == 'F') {
        /*
        10.F {
            x x
              x
              x
        }
        */
        drawTet(img,shape.pos.x,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y + 2,shape.shape_col,grid);
    }
    else if  (shape.shape == 'G') {
        /*
        11.G {
                x
            x x x
        }
        */
        drawTet(img,shape.pos.x + 2,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x,shape.pos.y + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 2,shape.pos.y + 1,shape.shape_col,grid);
    }
    else if (shape.shape == 'T') {
        /*
        12.T {
            x x x
              x
        }
        */
        drawTet(img,shape.pos.x,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 2,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y + 1,shape.shape_col,grid);
    }
    else if (shape.shape == 'H') {
        /*
        13.H {
              x
            x x
              x
        }
        */
        drawTet(img,shape.pos.x,shape.pos.y + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y + 2,shape.shape_col,grid);
    }
    else if (shape.shape == 'K') {
        /*
        14.K {
              x
            x x x
        }
        */
        drawTet(img,shape.pos.x + 1,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x,shape.pos.y + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 2,shape.pos.y + 1,shape.shape_col,grid);
    }
    else if (shape.shape == 'M') {
        /*
        15.M {
            x
            x x
            x
        }
        */
        drawTet(img,shape.pos.x,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x,shape.pos.y + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x,shape.pos.y + 2,shape.shape_col,grid);
    }   
    else if (shape.shape == 'Z') {
        /*
        16.Z {
            x x
              x x
        }
        */
        drawTet(img,shape.pos.x,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 2,shape.pos.y + 1,shape.shape_col,grid);
    }
    else if (shape.shape == 'N') {
        /*
        17.N {
              x
            x x
            x
        }
        */
        drawTet(img,shape.pos.x + 1,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x,shape.pos.y + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x,shape.pos.y + 2,shape.shape_col,grid);
    }
    else if (shape.shape == 'S') {
        /*
        18.S {
              x x
            x x
        }
        */
        drawTet(img,shape.pos.x + 1,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 2,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x,shape.pos.y + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y + 1,shape.shape_col,grid);
    }
    else if (shape.shape == 'P') {
        /*
        19.P {
            x
            x x
              x
        }
        */
        drawTet(img,shape.pos.x,shape.pos.y,shape.shape_col,grid);
        drawTet(img,shape.pos.x,shape.pos.y + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y + 1,shape.shape_col,grid);
        drawTet(img,shape.pos.x + 1,shape.pos.y + 2,shape.shape_col,grid);
    }

    return shape;
}

shape_STR generateNextShape(Picture &img, colour (&grid)[10][20]) {
    shape_STR next;
    pickRandomShape(next);
    next.pos = {13,16};
    next.shape_col = pickTetBlockColour();
    shapeDeets(next);

    drawTetShapes(img, next, grid);

    pickRandomPos(next);
    shapeDeets(next);
    return next;
}
bool genShapeSpace(colour (&grid)[10][20], shape_STR next) {
    bool clear = true;
    int i = 0;
    while (i < next.bot_points) {
        if (grid[next.bot_pos[i].x][next.bot_pos[i].y].g != my_chartreuse.g || 
            grid[next.bot_pos[i].x][next.bot_pos[i].y].b != my_chartreuse.b || 
            grid[next.bot_pos[i].x][next.bot_pos[i].y].r != my_chartreuse.r) {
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
        if (!(grid[shape.bot_pos[i].x][shape.bot_pos[i].y + 1].g == my_chartreuse.g
            && grid[shape.bot_pos[i].x][shape.bot_pos[i].y + 1].b == my_chartreuse.b
            && grid[shape.bot_pos[i].x][shape.bot_pos[i].y + 1].r == my_chartreuse.r)) 
            {
                clear = false;
            }
        i += 1;
    }
    if (shape.bot_pos[0].y > 18) {
        clear = false;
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