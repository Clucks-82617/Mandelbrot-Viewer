#pragma once
#include <vector>
#include <iostream>

struct Cartesian 
{
    double x;
    double y;
};

struct Complex
{
    double re;
    double im;
};


Complex squareIm(Complex num);
double modSquared(Complex num);

int doesDiverge(Cartesian coord, int iterations);

Complex genImCoord(double scaleFactor, double zoomFactor,  Cartesian xyCoord);