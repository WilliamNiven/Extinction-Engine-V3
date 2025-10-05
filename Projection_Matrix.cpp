// SETS UP MATRIX PROJECTION SO THAT IT MATCHES THE WINDOW SIZE //

#include "projection_Matrix.h"
#include <GLFW/glfw3.h>	

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);

	glMatrixMode(GL_PROJECTION); // Switch to the projection matrix
	glLoadIdentity(); // Reset the projection matrix

	float aspect = (float)width / (float)height;
	if (aspect >= 1.0f) {
		glOrtho(-aspect, aspect, -1.0f, 1.0f, -1.0f, 1.0f); // Set orthographic projection for wide windows
	}
	else {
		glOrtho(-1.0f, 1.0f, -1.0f / aspect, 1.0f / aspect, -1.0f, 1.0f); // Set orthographic projection for tall windows


		// gl0rtho (le, right, bottom, top, near, far) //
	}
}