#include <iostream>
#include <string>
#include <vector>
#include "Pixel.h"
using namespace std;


Pixel::Pixel(unsigned char r, unsigned char g, unsigned char b){
    red = r; 
    green = g;
    blue = b;
}

const unsigned char Pixel::GetRGB(int x) const{
    switch(x){
        case 0: return red;
        case 1: return green;
        case 2: return blue;
        default: return 0;
    }
}