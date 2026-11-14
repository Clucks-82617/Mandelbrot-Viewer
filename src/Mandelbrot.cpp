#include "Mandelbrot.h"


// Z_n+1 = (z_0)^2 + c 


imaginary squareIm(imaginary num) 
{
    imaginary z;
    z.re = (num.re * num.re) - (num.im * num.im);
    z.im = (2*(num.re * num.im));

    return z;
}

int simcoord(point coord, int iterations) 
{
    // squaring a complex number (x+iy)^2 = x^2 + 2xyi - y^2
    imaginary z;
    imaginary z_temp;

    z.re = (coord.x * coord.x) - (coord.y * coord.y); 
    z.im = 2*(coord.x * coord.y);

    for (int j=2; j<=(iterations); j++) {
        z_temp = squareIm(z);
        z.re = z_temp.re + (coord.x);
        z.im = z_temp.im + (coord.y);
    }
}

void checkDivergance(std::vector<int> pixels)
{}