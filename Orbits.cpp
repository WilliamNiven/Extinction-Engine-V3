#pragma once
// tiny helpers to get planet positions
// - planet_pos_AU(...)  : full kepler orbit (elliptical) in AU
// - circular_pos_AU(...) : quick circular orbit (handy for the Moon)
#include "Orbits.h"

// get heliocentric position (x,y,z) in AU for a planet
// T is "centuries since J2000" (T = days/36525)
 void planet_pos_AU(const Elements& el, double T,
    double& x, double& y, double& z)
{
    // 1) advance the elements to time T (base + rate * T)
    double a = el.a0 + el.adot * T;          // semi-major axis
    double e = el.e0 + el.edot * T;          // eccentricity
    double I = deg2rad*(el.I0 + el.Idot * T); // inclination
    double L = deg2rad*(el.L0 + el.Ldot * T); // mean longitude
    double Om = deg2rad*(el.Omega0 + el.Omegadot * T); // node
    double wpi = deg2rad*(el.varpi0 + el.varpidot * T); // long. of perihelion

    // 2) mean anomaly (how far around the orbit we are, roughly)
    double M = wrapPi(L - wpi);

    // 3) solve Kepler’s equation -> eccentric anomaly E
    double E = solveE(M, e);

    // 4) position in the orbital plane (perifocal)
    double cosE = std::cos(E), sinE = std::sin(E);
    double r = a * (1.0 - e * cosE);                          // distance
    double nu = std::atan2(std::sqrt(1.0 - e * e) * sinE,        // true anomaly
        cosE - e);

    // 5) rotate from orbital plane to ecliptic (J2000)
    double w = wpi - Om;           // argument of perihelion
    double u = w + nu;             // argument of latitude

    double cosO = std::cos(Om), sinO = std::sin(Om);
    double cosI = std::cos(I), sinI = std::sin(I);
    double cosu = std::cos(u), sinu = std::sin(u);

    // final 3D coordinates in AU
    x = r * (cosO * cosu - sinO * sinu * cosI);
    y = r * (sinO * cosu + cosO * sinu * cosI);
    z = r * (sinu * sinI);
}

// simple circular orbit (good enough for the Moon in this project)
// radius_AU    : orbit radius in AU
// period_days  : orbital period in days
// t_days       : elapsed days
// phase_deg    : starting angle (0..360) if you want to offset it
// inc_deg      : orbital tilt (inclination)
// Omega_deg    : longitude of ascending node (where the orbit crosses the plane)
 void circular_pos_AU(double radius_AU, double period_days, double t_days,
    double phase_deg, double inc_deg, double Omega_deg,
    double& x, double& y, double& z)
{
    // mean motion (how fast it goes around) in rad/day
    const double n = 2.0 * 3.14159265358979323846 / period_days;

    // current angle along the circle
    double M = n * t_days + deg2rad*(phase_deg);

    // rotate the circle by inclination + node to get 3D position
    double I = deg2rad*(inc_deg);
    double Om = deg2rad*(Omega_deg);
    double cosO = std::cos(Om), sinO = std::sin(Om);
    double cosI = std::cos(I), sinI = std::sin(I);
    double cosu = std::cos(M), sinu = std::sin(M);

    x = radius_AU * (cosO * cosu - sinO * sinu * cosI);
    y = radius_AU * (sinO * cosu + cosO * sinu * cosI);
    z = radius_AU * (sinu * sinI);
}