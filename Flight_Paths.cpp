#include "Flight_Paths.h"

////////////////////////////////////////////////////////////// SETTING UP VAOS AND VBOS ///////////////////////////////////////////////////////////////////


std::vector <GLuint> FlightPathVAOs;
std::vector <GLuint> FlightPathVBOs;
std::vector <GLsizei> FlightPathCount;


////////////////////////////////////////////////////// FUNTION TO RESIZE AND ARRANGE THE VAOS AND VBOS ////////////////////////////////////////////////////


void InitializeFlightPathBuffers(size_t numBodies) {
	FlightPathVAOs.resize(numBodies);
	FlightPathVBOs.resize(numBodies);
	FlightPathCount.resize(numBodies, 0);

	glGenVertexArrays((GLsizei)numBodies, FlightPathVAOs.data());
	glGenBuffers((GLsizei)numBodies, FlightPathVBOs.data());

	for (size_t i = 0; i < numBodies; ++i) {
		glBindVertexArray(FlightPathVAOs[i]);
		glBindBuffer(GL_ARRAY_BUFFER, FlightPathVBOs[i]);

		glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec3) * 4, nullptr, GL_DYNAMIC_DRAW);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);

	}
	glBindVertexArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void UpdateFlightPaths(const std::vector<std::vector <glm::vec3>>& FlightPaths) {

	if (FlightPaths.size() != FlightPathVBOs.size()) {
		std::cerr << "UpdateFlightPaths error; size mismatch";
		return;
	}
	for (size_t i = 0; i < FlightPaths.size(); ++i) {
		const auto& path = FlightPaths[i];

		if (!path.empty()) {
			glBindBuffer(GL_ARRAY_BUFFER, FlightPathVBOs[i]);
			glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(path.size() * sizeof(glm::vec3)), path.data(), GL_DYNAMIC_DRAW);
			FlightPathCount[i] = (GLsizei)path.size();
		}

		else {
			FlightPathCount[i] = 0;
		}
	}
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void DrawFlightPaths(const std::vector<Body> &bodies, GLint locBaseColor, GLint locModel) {
	for (size_t i = 0; i < FlightPathVAOs.size(); ++i) {
		GLsizei count = FlightPathCount[i];
		if (count > 0) {

			glm::mat4 model = glm::mat4(1.0f);
			glUniformMatrix4fv(locModel, 1, GL_FALSE, glm::value_ptr(model));

			glUniform3f(locBaseColor, bodies[i].r, bodies[i].g, bodies[i].b);
			glBindVertexArray(FlightPathVAOs[i]);
			glDrawArrays(GL_LINE_STRIP, 0, count); // use GL_LINE_STRIP for continuous curve
		}
	}
	glBindVertexArray(0);
}


std::vector<glm::vec3> computeFlightPath(const Body body, int steps, float dtPerStep) {
	std::vector<Body> bodiesCopy = { body };
	std::vector<glm::vec3> FlightPath;
	for (int i = 0; i < steps; i++) {
		calcGrav(bodiesCopy, dtPerStep);
		FlightPath.push_back(glm::vec3(bodiesCopy[0].pos_x, bodiesCopy[0].pos_y, bodiesCopy[0].pos_z));
	}
	return FlightPath;
}


 
std::vector<std::vector <glm::vec3>> computeFlightPaths(const std::vector<Body> bodies, int steps, float dtPerStep) {

	size_t n = bodies.size();
    std::vector <Body> bodiesCopy = bodies;
	std::vector<std::vector<glm::vec3>> FlightPaths;
	FlightPaths.resize(n);


	for (size_t b = 0; b < n; b++) {
		std::vector<Body> bodiesCopy = bodies;
        for (int i = 0; i < steps; i++) {
            calcGrav(bodiesCopy, dtPerStep);
            FlightPaths[b].push_back(glm::vec3(bodiesCopy[b].pos_x, bodiesCopy[b].pos_y, bodiesCopy[b].pos_z));

    
       
        }
		
    }
	return FlightPaths;
	}



glm::vec3 CatMullRom(const glm::vec3& p0, const glm::vec3& p1, const glm::vec3& p2, const glm::vec3& p3, float t) {
    float t2 = t * t;
    float t3 = t2 * t;

	return 0.5f * ((2.0f * p1) + (-p0 + p2) * t + (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3) * t2 + (-p0 + 3.0f * p1 - 3.0f * p2 + p3) * t3); // Catmull-Rom spline formula
}



std::vector<glm::vec3> generateSpline(const std::vector<glm::vec3>& points, int curveSegments) {
    std::vector<glm::vec3> curve; 
	if (points.size() < 4) return curve; // (You need at least 4 points to make a Catmull-Rom spline // 

    for (size_t i = 0; i < points.size() - 4; i++) {

        const glm::vec3& p0 = points[i];
		const glm::vec3& p1 = points[i + 1];
        const glm::vec3& p2 = points[i + 2];
		const glm::vec3& p3 = points[i + 3];

        for (int j = 0; j <= curveSegments; j++) {
                        float t = static_cast<float>(j) / static_cast<float>(curveSegments);
						curve.push_back(CatMullRom(p0, p1, p2, p3, t));
        }
    }
	return curve;
}



std::vector <std::vector<glm::vec3>> generateAllSplines(const std::vector <std::vector<glm::vec3>>& allPaths, int curveSegments) {
	
	std::vector <std::vector<glm::vec3>> allSplines; 
	allSplines.resize(allPaths.size());

	for (size_t i = 0; i < allPaths.size(); i++) {
		allSplines[i] = generateSpline(allPaths[i], curveSegments);
		if (!allSplines[i].empty()) {
			const auto& first = allSplines[i].front();
			const auto& last = allSplines[i].back();
		}
	}
	return allSplines;
}

std::vector<glm::vec3> computeOrbitPoints(const Elements& el, double T_start, int steps, double daysPerStep, float AU_TO_PX) {
	std::vector<glm::vec3> orbit;
	orbit.reserve(steps);

	for (int i = 0; i < steps; ++i) {
		double T = T_start + (i * daysPerStep) / 36525.0; // convert days to centuries
		double X, Y, Z;
		planet_pos_AU(el, T, X, Y, Z);

		orbit.emplace_back(float(X * AU_TO_PX), float(Y * AU_TO_PX), float(Z * AU_TO_PX));
	}

	return orbit;
}