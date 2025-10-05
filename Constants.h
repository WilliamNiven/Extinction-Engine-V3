// HEADER FILE, JUST USED TO DEFINE AND LINK GRAV CONST //

#pragma once
#include <cmath> 

extern const float G; // Gravitational constant

extern const float Pi; // Pi

extern const float deg2rad; // degrees to radians  void wrai(double x);

extern const float AU_to_PX; // Astronomical Units to Pixels (for rendering)

double wrapPi(double x); // wrap angle to ±π

constexpr double asecCy_to_degCy(double asec) { // arcsec per century to deg per century
	return asec / 3600.0;
}
	
extern const double solveE(double M, double e); // solve Kepler's equation


