#pragma once
#include <vector>
#include <iostream>
#include "Config.h"

Complex squareIm(Complex num);
double modSquared(Complex num);

int doesDiverge(Cartesian coord, int iterations);

Complex genImCoord(Cartesian xyCoord, double zoomFactor=1, double scaleFactor=SCALE_FACTOR);