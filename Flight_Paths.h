#pragma once


#ifndef FLIGHT_PATHS_H
#define FLIGHT_PATHS_H

#include <vector>
#include <cmath>
#include <iostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Grav_Calc.h"
#include "Body.h"
#include "Kepler_Elements.h"
#include "Orbits.h"


extern std::vector <GLuint> FlightPathVAOs;
extern std::vector <GLuint> FlightPathsVBOs;
extern std::vector <GLsizei> FlightPathCount;

void InitializeFlightPathBuffers(size_t numBodies);

void UpdateFlightPaths(const std::vector <std::vector<glm::vec3>>& FlightPaths);

void DrawFlightPaths(const std::vector<Body>& bodies, GLint locBaseColor, GLint locModel);

std::vector <std::vector <glm::vec3>> computeFlightPaths(std::vector<Body> bodies, int steps, float dtPerStep);

std::vector<glm::vec3> generateSpline(const std::vector<glm::vec3>& points, int curveSegments);

std::vector<std::vector<glm::vec3>> generateAllSplines(const std::vector <std::vector<glm::vec3>>& allPaths, int curveSegments);

std::vector<glm::vec3> computeOrbitPoints(const Elements& el, double T_start, int steps, double daysPerStep, float AU_TO_PX);

#endif
