#include "Kepler_Elements.h"
#include "Constants.h"   // for asecCy_to_degCy (arcsec/Cy -> deg/Cy)

/*
   This file just holds the orbital element *numbers* for each planet.

   Each block below fills an `Elements` struct with:
     a0, adot        -> semi-major axis (AU) and its change per century
     e0, edot        -> eccentricity and its change per century
     I0, Idot        -> inclination (deg) and change per century
     L0, Ldot        -> mean longitude (deg) and change per century
     varpi0, varpidot-> longitude of perihelion (deg) and change per century
     Omega0, Omegadot-> longitude of ascending node (deg) and change per century


*/

// ---------- Mercury ----------
const Elements MER = {
    0.38709927, 0.00000037,
    0.20563593, 0.00001906,
    7.00497902, -0.00594749,
    252.25032350, 149472.67411175,
    77.45779628, 0.16047689,
    48.33076593, -0.12534081
};

// ---------- Venus ----------
const Elements VEN = {
    0.72333566, 0.00000390,
    0.00677672, -0.00004107,
    3.39467605, -0.00078890,
    181.97909950, 58517.81538729,
    131.60246718, 0.00268329,
    76.67984255, -0.27769418
};

// ---------- Earth (Earth–Moon barycenter row from the JPL table) ----------
const Elements EAR = {
    1.00000261, 0.00000562,
    0.01671123, -0.00004392,
    -0.00001531, -0.01294668,
    100.46457166, 35999.37244981,
    102.93768193, 0.32327364,
    0.0, 0.0
};

// ---------- Mars ----------
const Elements MAR = {
    1.52371034, 0.00001847,
    0.09339410, 0.00007882,
    1.84969142, -0.00813131,
    -4.55343205, 19140.30268499,
    -23.94362959, 0.44441088,
    49.55953891, -0.29257343
};

// ---------- Jupiter ----------
// angle rate columns in the source are arcsec/century; we convert to deg/century.
const Elements JUP = {
    5.20336301, 0.00060737,
    0.04839266, -0.00012880,
    1.30530,    asecCy_to_degCy(-4.15),
    34.40438,   asecCy_to_degCy(10925078.35),
    14.75385,   asecCy_to_degCy(839.93),
    100.55615,  asecCy_to_degCy(1217.17)
};

// ---------- Saturn ----------
const Elements SAT = {
    9.53707032, -0.00301530,
    0.05415060, -0.00036762,
    2.48446,    asecCy_to_degCy(6.11),
    49.94432,   asecCy_to_degCy(4401052.95),
    92.43194,   asecCy_to_degCy(-1948.89),
    113.71504,  asecCy_to_degCy(-1591.05)
};

// ---------- Uranus ----------
const Elements URA = {
    19.19126393, 0.00152025,
    0.04716771, -0.00019150,
    0.76986,    asecCy_to_degCy(-2.09),
    313.23218,  asecCy_to_degCy(1542547.79),
    170.96424,  asecCy_to_degCy(1312.56),
    74.22988,   asecCy_to_degCy(-1681.40)
};

// ---------- Neptune ----------
const Elements NEP = {
    30.06896348, -0.00125196,
    0.00858587,   0.00002510,
    1.76917,     asecCy_to_degCy(-3.64),
    304.88003,   asecCy_to_degCy(786449.21),
    44.97135,    asecCy_to_degCy(-844.43),
    131.72169,   asecCy_to_degCy(-151.25)
};