// SUPER SIMPLE RENDERER FOR DRAWING CIRCLES, NEED TO MAKE 3D LATER //

#include "Renderer.h"
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>


#include "Constants.h"
#include "Orbits.h"


void drawSphere(float x, float y, float z, float radius, int longbands, int latbands,
    float r, float g, float b,
    std::vector<float>& vertices, std::vector<unsigned int>& indices)
{
    const float DegToRad = Pi / 180.0f;

    vertices.clear();
    indices.clear();

    for (int num1 = 0; num1 <= latbands; num1++) {
        float v = (float)num1 / (float)latbands;
        float phi = v * Pi;

        float cosPhi = cos(phi); // 
        float sinPhi = sin(phi); //

        for (int num2 = 0; num2 <= longbands; num2++) {
            float u = (float)num2 / (float)longbands;
            float theta = u * (2.0f * Pi);

            float cosTheta = cos(theta);
            float sinTheta = sin(theta);

            // unit-sphere position
            float px = radius * sinPhi * cosTheta;
            float py = radius * cosPhi;
            float pz = radius * sinPhi * sinTheta;

            // position scaled by radius
            vertices.push_back(x + px);
            vertices.push_back(y + py);
            vertices.push_back(z + pz);

            // normal (for a sphere centered at origin, normal = unit pos)
            vertices.push_back(px); // nx
            vertices.push_back(py); // ny
            vertices.push_back(pz); // nz

            // uv coordinates (optional; note seam at u=0==u=1)
            vertices.push_back(u); // u
            vertices.push_back(v); // v
        }
    }

    int vertsPerRow = longbands + 1;
    for (int y = 0; y < latbands; ++y) {
        for (int x = 0; x < longbands; ++x) {
            unsigned int a = y * vertsPerRow + x;
            unsigned int b = (y + 1) * vertsPerRow + x;
            unsigned int c = y * vertsPerRow + (x + 1);
            unsigned int d = (y + 1) * vertsPerRow + (x + 1);


            indices.push_back(a);
            indices.push_back(b);
            indices.push_back(c);

            indices.push_back(b);
            indices.push_back(d);
            indices.push_back(c);
        }
    }
}

void drawMeteors(const std::vector<Body>& meteors, GLuint VAO,
    const std::vector<unsigned int>& indices,
    GLint locModel, GLint locBaseColor, GLint locEmissionStrength)
{
    for (const Body& m : meteors)
    {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(m.pos_x, m.pos_y, m.pos_z));
        model = glm::scale(model, glm::vec3(m.radius));

        glUniformMatrix4fv(locModel, 1, GL_FALSE, glm::value_ptr(model));
        glUniform3f(locBaseColor, m.r, m.g, m.b);
        glUniform1f(locEmissionStrength, 0.5f);

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, (GLsizei)indices.size(), GL_UNSIGNED_INT, 0);
    }

    glBindVertexArray(0);
}


static GLuint lineVAO = 0;
static GLuint lineVBO = 0;

void InitializeLineData() {

    glGenVertexArrays(1, &lineVAO);
    glGenBuffers(1, &lineVBO);

    glBindVertexArray(lineVAO);
    glBindBuffer(GL_ARRAY_BUFFER, lineVBO);

    glBufferData(GL_ARRAY_BUFFER, 2 * 3 * sizeof(float), nullptr, GL_DYNAMIC_DRAW); // 2 points in 3d space

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
}
      
	
void drawFlightPath(GLuint shaderProgram, GLuint locModel, GLuint locBaseColor, int numVertices) {
    glm::mat4 model = glm::mat4(1.0f);
	glUniformMatrix4fv(locModel, 1, GL_FALSE, glm::value_ptr(model));
	glUniform3f(locBaseColor, 1.0f, 1.0f, 1.0f); // white color

    glBindVertexArray(lineVAO);
    glDrawArrays(GL_LINE_STRIP, 0, numVertices);
    glBindVertexArray(0);
}

// ---------------------- helpers used for drawing orbit rings ----------------------

// quick struct: orbital params at a specific time T (angles in radians)
struct OrbitalSet {
    double a, e, i, Omega, omega; // a=semi-major, e=ecc., i=incl, ?=node, ?=arg peri
};

// compute elements at time T (centuries since J2000) from the base + rates
inline OrbitalSet elementsAtT(const Elements& el, double T) {
    OrbitalSet o;
    o.a = el.a0 + el.adot * T;
    o.e = el.e0 + el.edot * T;

    // convert all angles to radians after adding their rates
    double I = deg2rad*(el.I0 + el.Idot * T);
    double L = deg2rad*(el.L0 + el.Ldot * T); // not used here, but shown for context
    double Om = deg2rad*(el.Omega0 + el.Omegadot * T);
    double wp = deg2rad*(el.varpi0 + el.varpidot * T);

    o.i = I;
    o.Omega = Om;
    o.omega = wp - Om; // argument of perihelion = ? - ?
    return o;
}

// take a point on the ellipse in the orbital plane and rotate it into ecliptic coords
inline void orbitalToEcliptic(double r, double nu,      // radius & true anomaly
    double Omega, double i, double omega,
    double& X, double& Y, double& Z)
{
    // precompute sines/cosines
    double cosO = std::cos(Omega), sinO = std::sin(Omega);
    double cosi = std::cos(i), sini = std::sin(i);
    double u = omega + nu; // argument of latitude
    double cosu = std::cos(u), sinu = std::sin(u);

    // standard rotation Rz(?)*Rx(i)*Rz(?) applied to [r cos?, r sin?, 0]
    X = r * (cosO * cosu - sinO * sinu * cosi);
    Y = r * (sinO * cosu + cosO * sinu * cosi);
    Z = r * (sinu * sini);
}



// create an orbit ring for the given elements at time T (centuries since J2000)
OrbitRing createOrbitRing(const Elements& el, double T, double AU_TO_PX, int segments) {
    OrbitalSet s = elementsAtT(el, T);
    if (segments < 16) segments = 16;

    std::vector<glm::vec3> vertices;
    vertices.reserve(segments + 1);

    // Generate points along the orbit using true anomaly
    for (int k = 0; k <= segments; ++k) {
        double nu = 2.0 * Pi * double(k) / double(segments);  // true anomaly

        // radius using polar equation of ellipse: r = a*(1-e^2)/(1 + e*cos(nu))
        double r = s.a * (1.0 - s.e * s.e) / (1.0 + s.e * std::cos(nu));

        double X, Y, Z;
        orbitalToEcliptic(r, nu, s.Omega, s.i, s.omega, X, Y, Z);

        vertices.emplace_back(float(X * AU_TO_PX),
            float(Y * AU_TO_PX),
            float(Z * AU_TO_PX));
    }

    // Create VAO/VBO for OpenGL
    OrbitRing ring{};
    ring.count = (GLsizei)vertices.size();
    ring.color = glm::vec3(1.0f); // white

    glGenVertexArrays(1, &ring.VAO);
    glGenBuffers(1, &ring.VBO);
    glBindVertexArray(ring.VAO);
    glBindBuffer(GL_ARRAY_BUFFER, ring.VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(glm::vec3),
        vertices.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
    glBindVertexArray(0);

    return ring;
}

void drawOrbitRing(const OrbitRing& ring) {
    glBindVertexArray(ring.VAO);
    glDrawArrays(GL_LINE_STRIP, 0, ring.count);
    glBindVertexArray(0);
   
}




    