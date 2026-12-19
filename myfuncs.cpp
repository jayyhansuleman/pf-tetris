//Jayyhan Suleman BSCS26002
#include "myfuncs.h"
#include "picture.h"
#include <iostream>
#include <fstream>
using namespace std;

int b = 0, g = 1, r = 2;

void drawToPicture(const char filename[], Picture &img) {
    char data_header[54];
    char padding[] = { 0,0,0 };
    int row_padding, pixel_offset;
    int R = img.H, C = img.W; 
    int r, c;
    int i = 0;
    fstream fin;
    fin.open(filename, ios::in | ios::out | ios::binary);

    if (!fin) {
        cout << "Background Error: Unable to open file\n";
    }
    else {
        fin.read(data_header, 54);
        if (fin.gcount() < 54) {
            cout << "Background Error: header cant be read" << endl;
        }
        else {
            pixel_offset = *((int*)&data_header[10]); // where pixel data starts
                row_padding = 0;
                if ((C * 3) % 4 != 0) row_padding = 4 - ((C * 3) % 4);
                r = R;
            while (r >= 0) {
                while (c < C) {
                    while (i < 3) {
                        fin.read((char*)&img.pic[r][c][i], 1);
                        i += 1;
                    }
                    c += 1;
                    i = 0;
                }
                r -= 1;
                c = 0;
            }
        }
    }
    fin.close();
}

void drawNumbers() {
    // draw 0

}

void drawHorizontalLine (Picture &img, int posX, int posY, int length, int thickness, colour col) {
    //check if valid
    if (posX >=0 && posX < img.W && posY < img.H && posY >= 0) {
        int i;
        int n = 0;
        while (n < thickness) {
            i = 0;
            while (i < length && (i + posX) < img.W) {
                img.pic[posY][posX][b] = col.b;
                img.pic[posY][posX][g] = col.g;
                img.pic[posY][posX][r] = col.r;
                i += 1;
            }
            n += 1;
        }
    }


}
