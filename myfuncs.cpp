//Jayyhan Suleman BSCS26002
#include "myfuncs.h"
#include "picture.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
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
    srand(time(0));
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

void drawTet(Picture &img, int box0, int box1, colour col) {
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
}