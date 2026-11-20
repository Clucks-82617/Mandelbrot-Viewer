#pragma once
#include <vector>
#include <iostream>

struct cartesian 
{
    double x;
    double y;
};

struct imaginary
{
    double re;
    double im;
};


imaginary squareIm(imaginary num);
int modSquared(imaginary num);

bool doesDiverge(cartesian coord, int iterations);

cartesian genImCoord(int scaleFactor, float zoomFactor,  cartesian xyCoord);