#include "Mandelbrot.h"


// Z_n+1 = (z_0)^2 + c 


Complex squareIm(Complex z) 
{
    // squaring a Complex number (x+iy)^2 = x^2 + 2xyi - y^2
    Complex sqrz;
    sqrz.re = (z.re * z.re) - (z.im * z.im);
    sqrz.im = 2*z.re*z.im;
    return sqrz;
}

double modSquared(Complex z)
{
    double modz;
    Complex sqrz;
    sqrz.re = (z.re*z.re);
    sqrz.im = (z.im*z.im);
    modz = sqrz.re + sqrz.im;
    return modz;
}

// Returns the number of iterations a coord takes to escape, 0 = didnt diverge
int doesDiverge(Complex coord, int iterations) 
{
    
    Complex z;
    Complex z_temp;

    z.im = 0; 
    z.re = 0;
    
    if (isCardioid(coord)) {
        return 0;
    }

    for (int i=1; i<=(iterations); i++) {
        z_temp = squareIm(z);
        z.re = z_temp.re + (coord.re);
        z.im = z_temp.im + (coord.im);

        if (modSquared(z) > 4) {
            return i;             
        }
    }
    return 0;
}

// Converts a coord (sfml starts from top left) to complex centred around the`
Complex genComplexCoord(Cartesian xyCoord, double zoomFactor, Complex centre, double scaleFactor)
{
    Complex outputCoord;
    // making the centre around the middle of the screen (instead of top left)
    outputCoord.re = xyCoord.x - (WIDTH/2.0);
    outputCoord.im = (HEIGHT/2.0) - xyCoord.y;

    // using scalefactor to make them into complex coords and zoomfactor for zoom
    outputCoord.re = ((outputCoord.re / zoomFactor) * scaleFactor) + centre.re;
    outputCoord.im = ((outputCoord.im / zoomFactor) * scaleFactor) + centre.im;

    //std::cout << outputCoord.re << "\n" << outputCoord.im;
    return outputCoord;
}

// uses genComplexCoord to convert all cartesian coords to complex
void convertAllCoords(double zoomFactor) 
{
    for (int y=0;y<HEIGHT;y++) {
        for (int x=0;x<WIDTH; x++) {
            Complex compCoord = genComplexCoord({x, y}, zoomFactor);
            compCoords[y][x] = {compCoord.re, compCoord.im};
        }
    }
};
