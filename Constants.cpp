// THIS IS USED IN BOTH CALCULATORS SO I THOUGHT IT WOULD BE BEST TO PUT IT IN A SEPARATE FILE (NOT REAL VALUE BECAUSE MASSES RIGHT NOW ARE TOO SMALL) //

#include "Constants.h"

const float G = 0.66743f; // Gravitational constant

const float Pi = 3.14159265359f; // Pi

const float deg2rad = 0.017453292519943295769236907684886; // degrees to radians

const float AU_to_PX = 220.f; // Astronomical Units to Pixels (for rendering)

double wrapPi(double x) {
	while (x > Pi) x -= 2.0 * Pi;
	while (x < -Pi) x += 2.0 * Pi;
    return x;
}


const double solveE(double M, double e) {
    double E = M; // decent starting guess when e isn’t crazy
    for (int i = 0; i < 8; ++i) {         // a handful of iterations is enough
        double f = E - e * std::sin(E) - M;   // equation value
        double fp = 1.0 - e * std::cos(E);     // derivative wrt E
        E -= f / fp;                            // Newton step
    }
	return E;

}
