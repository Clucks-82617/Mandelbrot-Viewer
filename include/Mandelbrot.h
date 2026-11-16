#pragma once
#include <vector>
#include <iostream>

std::vector<int> pixels;
std::vector<bool> doesDiverge;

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

int simCoord(point coord, int iterations);