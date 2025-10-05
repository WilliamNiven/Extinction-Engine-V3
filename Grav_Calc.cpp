// THIS IS THE FUNCTION TO CALCULATE ALL OF THE GRAVITY FOR EVERY OBJECT ADDED TO "BODIES" //

#include <iostream>
#include <cmath>
#include <vector>
#include <GLFW/glfw3.h>
#include "Grav_Calc.h"
#include "Body.h"
#include "Constants.h"


void calcGrav(std::vector<Body>&bodies, float dt) {
	std::vector<float> accel_x(bodies.size(), 0.0f); // Initialize acceleration vectors
	std::vector<float> accel_y(bodies.size(), 0.0f);
	std::vector<float> accel_z(bodies.size(), 0.0f);

	for (int i = 0; i < bodies.size(); ++i) {
		for (int j = 0; j < bodies.size(); ++j) {
			if (i == j) continue; // (if same, dont run, to avoid self gravity) //
			float dx = bodies[j].pos_x - bodies[i].pos_x;
			float dy = bodies[j].pos_y - bodies[i].pos_y;
			float dz = bodies[j].pos_z - bodies[i].pos_z;
			float distanceSquared = (dx * dx) + (dy * dy) + (dz* dz);
			float distance = sqrt(distanceSquared);
           
			if (distance < 1e-6) distance = 1e-6; // (Otherwise it dividing by 0) However, this causes them to ping off when their radiuses get too close, need to work on colision detection. // //

			float force = G * bodies[j].mass / distanceSquared;

			accel_x[i] += force * dx / distance;
			accel_y[i] += force * dy / distance;
			accel_z[i] += force * dz / distance;
		}
	}

	for (size_t i = 0; i < bodies.size(); i++) {
		bodies[i].vel_x += accel_x[i] * dt;
		bodies[i].vel_y += accel_y[i] * dt;
		bodies[i].vel_z += accel_z[i] * dt;

		bodies[i].pos_x += bodies[i].vel_x * dt;
		bodies[i].pos_y += bodies[i].vel_y * dt;
		bodies[i].pos_z += bodies[i].vel_z * dt;
	}
}

void calcGravMet(std::vector<Body>& bodies, std::vector<Body>& meteors, float dt) {
	std::vector<float> accel_x(meteors.size(), 0.0f); // Initialize acceleration vectors
	std::vector<float> accel_y(meteors.size(), 0.0f);
	std::vector<float> accel_z(meteors.size(), 0.0f);

	for (int i = 0; i < meteors.size(); ++i) {
		for (int j = 0; j < bodies.size(); ++j) {
			float dx = bodies[j].pos_x - meteors[i].pos_x;
			float dy = bodies[j].pos_y - meteors[i].pos_y;
			float dz = bodies[j].pos_z - meteors[i].pos_z;
			float distanceSquared = (dx * dx) + (dy * dy) + (dz * dz);
			float distance = sqrt(distanceSquared);

			if (distance < 1e-6) distance = 1e-6; // (Otherwise it dividing by 0) However, this causes them to ping off when their radiuses get too close, need to work on colision detection. // //

			float force = G * bodies[j].mass / distanceSquared;

			accel_x[i] += force * dx / distance;
			accel_y[i] += force * dy / distance;
			accel_z[i] += force * dz / distance;
		}
	}

	for (size_t i = 0; i < meteors.size(); i++) {
		meteors[i].vel_x += accel_x[i] * dt;
		meteors[i].vel_y += accel_y[i] * dt;
		meteors[i].vel_z += accel_z[i] * dt;

		meteors[i].pos_x += meteors[i].vel_x * dt;
		meteors[i].pos_y += meteors[i].vel_y * dt;
		meteors[i].pos_z += meteors[i].vel_z * dt;
	}
}