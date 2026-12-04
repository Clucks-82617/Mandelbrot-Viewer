#pragma once
#include <vector>
#include <iostream>
#include "Config.h"



Complex squareIm(Complex num);
double modSquared(Complex num);

int doesDiverge(Complex coord, int iterations=1000);

Complex genComplexCoord(Cartesian xyCoord, double zoomFactor=1, double scaleFactor=SCALE_FACTOR);
void genAllComplexCoords(Cartesian xyCoord);


void convertAllCoords(double zoomFactor=1.00);