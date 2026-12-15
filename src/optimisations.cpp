#include "Optimisations.h"

bool isCardioid(Complex coord)
{
    double xMinusQuater = (coord.re-0.25);
    double q = ((xMinusQuater)*(xMinusQuater)) + (coord.im*coord.im);

    if ((4*q*(q+xMinusQuater)) <= (coord.im*coord.im)) {
        return true;
    }
    
    return false;
}