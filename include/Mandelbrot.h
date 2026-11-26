#pragma once
#include <vector>
#include <iostream>
#include "Config.h"



Complex squareIm(Complex num);
double modSquared(Complex num);

int doesDiverge(Cartesian coord, int iterations);

Complex genComplexCoord(Cartesian xyCoord, double zoomFactor=1, double scaleFactor=SCALE_FACTOR);
void genAllComplexCoords(Cartesian xyCoord);


void convertAllCoords();