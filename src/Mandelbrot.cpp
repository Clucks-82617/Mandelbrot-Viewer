#include "Mandelbrot.h"



// Z_n+1 = (z_0)^2 + c 


imaginary squareIm(imaginary z) 
{
    // squaring a complex number (x+iy)^2 = x^2 + 2xyi - y^2
    imaginary sqrz;
    sqrz.re = (z.re * z.re) - (z.im * z.im);
    sqrz.im = (2*(z.re * z.im));

    return sqrz;
}

int modSquared(imaginary z)
{
    int modz;
    imaginary sqrz = squareIm(z);
    
    modz = sqrz.re + sqrz.im;
    return modz;
}


bool doesDiverge(cartesian coord, int iterations) 
{
    
    imaginary z;
    imaginary z_temp;

    z.re = (coord.x * coord.x) - (coord.y * coord.y); 
    z.im = 2*(coord.x * coord.y);

    for (int j=2; j<=(iterations); j++) {
        z_temp = squareIm(z);
        z.re = z_temp.re + (coord.x);
        z.im = z_temp.im + (coord.y);

        if (modSquared(z) > 4) {
            std::cout << "(" << coord.x << "," << coord.y << ") diverged at " << j <<" iterations";
            return true; 
        }
    }
    return false;
}

cartesian genImCoord(int scaleFactor, float zoomFactor, cartesian xyCoord)
{
    cartesian outputCoord;
    outputCoord.x = xyCoord.x * scaleFactor * zoomFactor;
    outputCoord.y = xyCoord.y * scaleFactor * zoomFactor;

    return outputCoord;
}