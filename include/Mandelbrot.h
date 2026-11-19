#pragma once
#include <vector>
#include <iostream>

struct point 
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

bool doesDiverge(point coord, int iterations);