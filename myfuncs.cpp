//Jayyhan Suleman BSCS26002

#include "picture.h"
#include "helper.h"
#include "myfuncs.h"
#include <iostream>
#include <fstream>
using namespace std;

void drawToPicture(const char filename[], int W, int H, Picture &img) {
    fstream fin;
    fin.open(filename, ios::in | ios::out);

    if (!fin) {
        cout << "Unable to open file\n";
    }
    else {
        
    }

}