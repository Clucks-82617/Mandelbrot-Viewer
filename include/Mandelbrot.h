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
imaginary modIm(imaginary num);

int simCoord(std::vector<int> coords, int iterations);