#pragma once

// Kepler elements (mean elements at J2000 + centennial rates)
struct Elements {
    double a0, adot;      // AU, AU/Cy
    double e0, edot;      // -,  -/Cy
    double I0, Idot;      // deg, deg/Cy
    double L0, Ldot;      // deg, deg/Cy  (mean longitude)
    double varpi0, varpidot;// deg, deg/Cy  (longitude of perihelion)
    double Omega0, Omegadot;// deg, deg/Cy  (longitude of ascending node)
};

// 1800–2050 JPL table — declarations only.

extern const Elements MER;
extern const Elements VEN;
extern const Elements EAR;
extern const Elements MAR;
extern const Elements JUP;
extern const Elements SAT;
extern const Elements URA;
extern const Elements NEP;
