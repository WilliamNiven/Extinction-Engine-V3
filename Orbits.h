#pragma once
#ifndef ORBITS_H
#define ORBITS_H

#include <cmath>        // sin, cos, atan2, sqrt
#include <vector>
#include "Constants.h"   // deg2rad, wrapPi, solveE
#include "Kepler_Elements.h" // Elements struct


void planet_pos_AU(const Elements& el, double T, double& x, double& y, double& z);

void circular_pos_AU(double radius_AU, double period_days, double t_days, double phase_deg, double inc_deg, double Omega_deg, double& x, double& y, double& z);

#endif