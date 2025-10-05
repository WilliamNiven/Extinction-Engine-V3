// HEADER FILE, JUST USED TO DEFINE AND LINK GRAV CALC //
#pragma once
#ifndef GRAV_CALC_H
#define GRAV_CALC_H

#include "Body.h"


void calcGrav(std::vector<Body> &bodies, float deltaTime);

void calcGravMet(std::vector<Body>& bodies, std::vector<Body>& meteors, float deltaTime);

#endif // !UNIVERAL_GRAV_CALC_H