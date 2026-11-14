#include "Mandelbrot.h"


// Z_n+1 = (z_0)^2 + c 

int simcoord(point coord, int iterations) 
{
    // squaring a complex number (x+iy)^2 = x^2 + 2xyi - y^2
    imaginary z;
    imaginary z_old; 

    z.re = (coord.x * coord.x) - (coord.y * coord.y); 
    z.im = 2*(coord.x * coord.y);
    z_old = z;

    for (int j=2; j<=(iterations); j++) {
        z.re = (z.re * z.re) - (z.im * z.im) + (coord.x);
        z.im = (2*(z.im * z_old.re)) + (coord.y);
        z_old = z;
    }
}

void checkDivergance(std::vector<int> pixels)
{}