#include "Mandelbrot.h"
#include "config.h"


// Z_n+1 = (z_0)^2 + c 


Complex squareIm(Complex z) 
{
    // squaring a Complex number (x+iy)^2 = x^2 + 2xyi - y^2
    Complex sqrz;
    sqrz.re = (z.re * z.re) - (z.im * z.im);

    return sqrz;
}

double modSquared(Complex z)
{
    double modz;
    Complex sqrz;
    sqrz.re = (z.re*z.re);
    sqrz.im= (z.im*z.im);
    modz = sqrz.re + sqrz.im;
    return modz;
}


int doesDiverge(Cartesian coord, int iterations) 
{
    
    Complex z;
    Complex z_temp;

    z.im = 0; 
    z.re = 0;

    for (int j=1; j<=(iterations); j++) {
        z_temp = squareIm(z);
        z.re = z_temp.re + (coord.x);
        z.im = z_temp.im + (coord.y);

        if (modSquared(z) > 4) {
            std::cout << "(" << coord.x << "," << coord.y << ") diverged at " << j <<" iterations" << "\n";
            return j; 
        }
    }
    return 0;
}

Complex genImCoord(double scaleFactor, double zoomFactor, Cartesian xyCoord)
{
    Complex outputCoord;
    // making the centre around the middle of the screen (instead of top left)
    outputCoord.re = xyCoord.x - (WIDTH/2);
    outputCoord.im = (HEIGHT/2) - xyCoord.y;

    outputCoord.re = ((outputCoord.re / zoomFactor) * scaleFactor) + centre.re;
    outputCoord.im = ((outputCoord.im / zoomFactor) * scaleFactor) + centre.im;

    return outputCoord;
}