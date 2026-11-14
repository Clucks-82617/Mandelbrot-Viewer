#pragma once
#include <vector>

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


int simCoord(std::vector<int> coords, int iterations);
void checkDivergance(std::vector<int> pixels);
