// HEADER FILE, JUST USED TO DEFINE AND LINK GRAV RENDERER //
#pragma once
#ifndef RENDERER_H
#define RENDERER_H

#include <vector>
#include <glm/glm.hpp>
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Kepler_Elements.h"
#include "Constants.h"
#include "Body.h"

void drawSphere (float x, float y, float z, float radius, int longbands, int latbands, 
	float r, float g, float b,
	std::vector <float> &vertices, std::vector <unsigned int> &indices);


void drawMeteors(const std::vector<Body>& meteors, GLuint VAO, const std::vector<unsigned int>& indices, GLint locModel, GLint locBaseColor, GLint locEmissionStrength);


void InitializeLineData();


void drawFlightPath(GLuint shaderProgram, GLuint locModel, GLuint locBaseColor, int numVertices);

// Need VAOs and VBOs for each ring

struct OrbitRing {
	GLuint VAO = 0;
	GLuint VBO = 0;
	GLsizei count = 0;
	glm::vec3 color{ 1.0f, 1.0f, 1.0f };
};

OrbitRing createOrbitRing(const Elements& el, double T, double AU_TO_PX, int segments);

void drawOrbitRing(const OrbitRing& ring);

#endif // !RENDERER_H
