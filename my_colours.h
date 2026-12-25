//Jayyhan Suleman BSCS26002
#ifndef MY_COLOURS_H
#define MY_COLOURS_H

struct colour {
    int g;
    int b;
    int r;
};

inline const colour my_black = {0,0,0};
inline const colour my_white = {255,255,255};
inline const colour my_red = {0,0,255};
inline const colour my_blue = {0,255,0};
inline const colour my_green = {255,0,0};
inline const colour my_yellow = {255,0,255};

inline const colour my_chartreuse = {180,50,0}; //this is actually dark green
//inline const colour my_chartreuse = {235,177,108}; //im so sorry real chartreuse
inline const colour my_darkgreen = {150, 60, 0};

inline const colour my_lightCyan = { 233, 237, 108 };
inline const colour my_deepBlue  = {   0, 226,   0 };
inline const colour my_goldenrod = { 162,  56, 229 };
inline const colour my_lemon     = { 241,  79, 240 };
inline const colour my_limeGreen = { 234,  10, 109 };
inline const colour my_violet    = {  28, 231, 145 };
inline const colour my_crimson   = {  47,  32, 217 }; 



#endif

//colour for tetris blocks taken from https://github.com/tsparticles/tsparticles/blob/814efd3b661df2e0594168430926331ff753a0e6/palettes/gaming/tetris/README.md#1
//