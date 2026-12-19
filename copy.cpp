#include <iostream>
#include <fstream>
#include <cstdio>
using namespace std;
 
const int MAX_R = 1000;   // maximum rows (height) the program can handle
const int MAX_C = 1000;   // maximum columns (width) the program can handle
 
// 3D array: pic[row][column][channel]
// channel 0 = Blue, 1 = Green, 2 = Red   (BMP stores colours as B, G, R)
// GLOBAL on purpose: 1000 x 1000 x 3 = 3 MB is too big for the stack.
unsigned char pic[MAX_R][MAX_C][3];

 
int makeimg() {
    char data_header[54];
    char padding[] = { 0,0,0 };
    int R, C, row_padding, pixel_offset;
    int r, c;
 
    // ---------- 1. open the input file ----------
    ifstream filein("input.bmp", ios::in | ios::binary);
    if (!filein) {
        cout << "input.bmp could not be opened" << endl;
        return -1;
    }
 
    // ---------- 2. read and check the 54-byte header ----------
    filein.read(data_header, 54);
    if (filein.gcount() < 54) {
        cout << "header could not be read" << endl;
        return -1;
    }
    if (data_header[0] != 'B' || data_header[1] != 'M') {
        cout << "This is not a BMP file" << endl;
        return -1;
    }
    if (data_header[28] != 24) {
        cout << "Only 24-bit BMP files are supported" << endl;
        return -1;
    }
 
    C = *((int*)&data_header[18]);            // width  (bytes 18-21)
    R = *((int*)&data_header[22]);            // height (bytes 22-25)
    pixel_offset = *((int*)&data_header[10]); // where pixel data starts
 
    if (pixel_offset != 54) {
        cout << "Pixel data does not start at byte 54" << endl;
        return -1;
    }
    if (R > MAX_R || C > MAX_C) {
        cout << "Image is " << C << " x " << R
            << ", but the maximum is " << MAX_C << " x " << MAX_R << endl;
        return -1;
    }
 
    row_padding = 0;
    if ((C * 3) % 4 != 0) row_padding = 4 - ((C * 3) % 4);
 
    printf("Rows: %d  Cols: %d  Padding per row: %d bytes\n", R, C, row_padding);
 
    // ---------- 3. read pixels: one whole row at a time ----------
    // pic[r] is one row: C pixels x 3 bytes, stored next to each other in memory,
    // exactly like one row in the file. So we can read it in one go.
 
    ///////////////////////////////////////////////////////////////////
    // Use pic[r][c][0] (blue), pic[r][c][1] (green), pic[r][c][2] (red)
    // Remember: r = 0 is the BOTTOM row of the picture.
 
 
 
    ///////////////////////////////////////////////////////////////////

 
    return 0;
}
