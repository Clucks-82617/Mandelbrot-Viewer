#pragma once
#include "Types.h"

const int WIDTH = 800;
const int HEIGHT = 600;

const double SCALE_FACTOR = 3.5/WIDTH;

inline bool hasChanged = true;
inline double Zoom_Factor = 1.00;
inline Complex Centre = {-0.5, 0.0};
inline std::vector<std::vector<Complex>> compCoords(HEIGHT, std::vector<Complex>(WIDTH));
