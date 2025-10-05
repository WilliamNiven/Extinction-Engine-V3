// THIS IS THE MAIN FILE FOR THE SIMULATION LOOP // 
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_inverse.hpp>
#include <iostream>
#include <cmath>
#include <windows.h>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>


#include "Renderer.h"
#include "Projection_Matrix.h"
#include "Buttons.h"
#include "Grav_Calc.h"
#include "Body.h"
#include "Flight_Paths.h"
#include "Constants.h"
#include "Kepler_Elements.h"
#include "Orbits.h"
#include "Collision_Detection.h"


//////////////////////////////////////////////////////////////// SHADER COMPILER FUNCTIONS ////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

GLuint compileShader(GLenum type, const char* src) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        std::cerr << "Shader compilation error:\n" << infoLog << std::endl;
    }
    return shader;
}

// Function to create a shader program from vertex and fragment shader sources // 

GLuint createShaderProgram(const char* vsrc, const char* fsrc) {
    GLuint vs = compileShader(GL_VERTEX_SHADER, vsrc);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fsrc);

    GLuint prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glLinkProgram(prog);

    GLint success;
    glGetProgramiv(prog, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetProgramInfoLog(prog, 512, nullptr, infoLog);
        std::cerr << "Program link error:\n" << infoLog << std::endl;
    }

    glDeleteShader(vs);
    glDeleteShader(fs);

    return prog;
}

//////////////////////////////////////////////////////////////// RAW SHADER CODE IN STRINGS ////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

static const char* VertexShaderSource = R"GLSL(
#version 330 core
layout(location=0) in vec3 inPos;
layout(location=1) in vec3 inNormal;
uniform mat4 model, view, proj;
out vec3 fragPos;
out vec3 normal;
void main() {
    vec4 worldPos = model * vec4(inPos, 1.0);
    fragPos = worldPos.xyz;
    normal = mat3(transpose(inverse(model))) * inNormal;
    gl_Position = proj * view * worldPos;
}
)GLSL";

static const char* FragmentShaderSource = R"GLSL(
#version 330 core
in vec3 fragPos;
in vec3 normal;
uniform vec3 lightPos, viewPos, baseColor;
out vec4 outColor;
uniform float emissionStrength;
void main() {
    vec3 N = normalize(normal);
    vec3 L = normalize(lightPos - fragPos);
    vec3 V = normalize(viewPos - fragPos);
    vec3 R = reflect(-L, N);
    float diff = max(dot(N,L), 0.0);
    float spec = diff>0.0 ? pow(max(dot(R,V),0.0), 32.0) : 0.0;
vec3 diffuse = diff * baseColor;
vec3 specular = spec * vec3(1.0);
vec3 ambient = 0.08 * baseColor;
vec3 emission = emissionStrength * baseColor;

    vec3 color = ambient + diffuse + specular + emission;
    outColor = vec4(color, 1.0);

}
)GLSL";


////////////////////////////////////////////////////////////////////////// SETTING UP SOME GLOBAL VARIABLES ///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

float camera_yaw = 0.0f;
float camera_pitch = 0.0f;
float camera_z = 0.0f;
float camera_zoom = 0.1f;
glm::vec3 camera_target(0.0f, 0.0f, 0.0f);

std::vector <Body> bodies; // this is where we store all the info about the objects //

std::vector <Body> meteors;

std::vector<const Elements*> elements;

//////////////////////////////////////////////////////////////////// OPENING A WINDOW AND INITIALISING OPENGL /////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



void spawnMeteor(std::vector<Body>& meteors, const glm::vec3& worldPos)
{
    Body m{};
    m.pos_x = worldPos.x;
    m.pos_y = worldPos.y;
    m.pos_z = worldPos.z;

    // Generate random direction
    float theta = ((float)rand() / RAND_MAX) * 2.0f * 3.14159265f;  // 0 to 2π
    float phi = acos(2.0f * ((float)rand() / RAND_MAX) - 1.0f);      // 0 to π
    glm::vec3 dir;
    dir.x = sin(phi) * cos(theta);
    dir.y = sin(phi) * sin(theta);
    dir.z = cos(phi);

    // Random speed
    float speed = 0.1f + ((float)rand() / RAND_MAX) * 20.f; // range 0.1 to 1.0

    // Set velocity
    m.vel_x = dir.x * speed;
    m.vel_y = dir.y * speed;
    m.vel_z = dir.z * speed;

    m.radius = 0.3f;
    m.r = 1.0f;
    m.g = 0.3f;
    m.b = 0.1f;
    m.mass = 1.0f;

    meteors.push_back(m);
}


int main(void) {


    /* Initialize the library */
    if (!glfwInit())
        return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


    GLFWwindow* window = glfwCreateWindow(1200, 1200, "Extinction Engine", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }


    /* Make the window's context current */
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);


    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);

    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    std::vector<float> vertices; // this is we put the vertex data for the spheres
    std::vector<unsigned int> indices; // this is where we put the index data for the spheres

    drawSphere(0.0f, 0.0f, 0.0f, 1.0f, 40, 40, 1.f, 1.f, 1.f, vertices, indices);

    InitializeLineData();

    if (!vertices.empty()) {
        std::cout << "First vertex: ";
        for (int i = 0; i < 8 && i < vertices.size(); i++) {
            std::cout << vertices[i] << " ";
        }
        std::cout << std::endl;
    }

    ////////////////////////////////////////////////////////////////////// STUFF FOR RENDERING THE SPHERES /////////////////////////////////////////////////////////////////////////
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    GLuint VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    GLuint shaderProgram = createShaderProgram(VertexShaderSource, FragmentShaderSource); // Compile and link shaders

    GLint locModel = glGetUniformLocation(shaderProgram, "model");
    GLint locView = glGetUniformLocation(shaderProgram, "view");
    GLint locProj = glGetUniformLocation(shaderProgram, "proj");
    GLint locLightPos = glGetUniformLocation(shaderProgram, "lightPos");
    GLint locViewPos = glGetUniformLocation(shaderProgram, "viewPos");
    GLint locBaseColor = glGetUniformLocation(shaderProgram, "baseColor");
    GLint locemissionStrength = glGetUniformLocation(shaderProgram, "emissionStrength");

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    if (!vertices.empty())
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    else
        std::cerr << "Vertex data is empty!" << std::endl; //this is annoyingly bad.


    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    if (!indices.empty())
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
    else
        std::cerr << "Index data is empty!" << std::endl; //this is annoyingly bad.


    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);


    /////////////////////////////////////////////////////////////////// BUTTONS AND WINDOW SIZING STUFF ////////////////////////////////////////////////////////////////////////////
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    framebuffer_size_callback(window, width, height); // INITIAL CALL TO SET THE VIEWPORT TO THE WINDOW SIZE //

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetCursorPosCallback(window, cursor_position_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetKeyCallback(window, key_callback);

    ////////////////////////////////////////////////////////////////////////////////  DELTA TIME ///////////////////////////////////////////////////////////////////////////////////
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


    // Delta is a way to make sure that time is consistant no matter the framerate (that way its the same for different computors/window sizes)

    float deltaTime = 0.0f;  // Time between current frame and last frame
    float lastFrame = 0.0f;  // Time of last frame

    float updateInterval = 1.0f;
    float timeSinceLastUpdate = 0.0f;

	double timeFactor = 1.0; // this is a multiplier for the time in the simulation, so if you want to speed it up or slow it down you can change this value //
    double t_days = 0.0; // time in days for the simulation //
    double days_per_frame = 0.016666667; // how many days pass in the simulation per frame  need to add way to change this to change speed // 


    //////////////////////////////////////////////////////////////////// FILLING UP THE VECTOR (BODIES) WITH OBJECTS (THE PLANETS) /////////////////////////////////////////////////
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


    // Body X { pos_x,  pos_y,  pos_z    vel_x,   vel_y,   vel_z    mass,    radius,   r,     g,     b };


    Body sun{ 0.0f,   0.0f,   0.0f,    0.0f,    0.0f,    0.0f,    333.0f,        20.0f,   1.00f,   1.00f,   0.00f };
    Body mer{ 0.0f,   0.0f,   0.0f,    0.0f,    0.0f,    0.0f,    0.55f,         2.0f,    0.85f,   0.78f,   0.70f };
    Body ven{ 0.0f,   0.0f,   0.0f,    0.0f,    0.0f,    0.0f,    8.15f,         4.0f,    0.95f,   0.85f,   0.65f };
    Body ear{ 0.0f,   0.0f,   0.0f,    0.0f,    0.0f,    0.0f,    10.0f,         4.0f,    0.60f,   0.80f,   1.00f };
    Body mar{ 0.0f,   0.0f,   0.0f,    0.0f,    0.0f,    0.0f,    1.07f,         3.0f,    0.95f,   0.55f,   0.45f };
    Body jup{ 0.0f,   0.0f,   0.0f,    0.0f,    0.0f,    0.0f,    317.0f,        10.0f,   0.93f,   0.86f,   0.75f };
    Body sat{ 0.0f,   0.0f,   0.0f,    0.0f,    0.0f,    0.0f,    95.2f,         8.5f,    0.95f,   1.00f,   0.20f };
    Body ura{ 0.0f,   0.0f,   0.0f,    0.0f,    0.0f,    0.0f,    14.5f,         6.0f,    0.75f,   0.88f,   0.95f };
    Body nep{ 0.0f,   0.0f,   0.0f,    0.0f,    0.0f,    0.0f,    17.1f,         6.0f,    0.65f,   0.78f,   0.95f };
    Body moo{ 0.0f,   0.0f,   0.0f,    0.0f,    0.0f,    0.0f,    0.0f,          1.5f,    0.85f,   0.85f,   0.90f };

    // add it to the vector //


    bodies.push_back(mer);
    bodies.push_back(ven);
    bodies.push_back(ear);
    bodies.push_back(mar);
    bodies.push_back(jup);
    bodies.push_back(sat);
    bodies.push_back(ura);
    bodies.push_back(nep);
    bodies.push_back(moo);
    bodies.push_back(sun);

    //////////////////////////////////////////////////////////////// FILL ELEMENTS VERTEX ////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


    elements.push_back(&MER);
    elements.push_back(&VEN);
    elements.push_back(&EAR);
    elements.push_back(&MAR);
    elements.push_back(&JUP);
    elements.push_back(&SAT);
    elements.push_back(&URA);
    elements.push_back(&NEP);


    std::vector<OrbitRing> orbitRings;

    orbitRings.clear();
    for (size_t i = 0; i < elements.size(); i++) {
        orbitRings.push_back(createOrbitRing(*elements[i], 0.0f, AU_to_PX, 200));
    }


    /////////////////////////////////////////////////////////////////// METEOR FLIGHTPATH STUFF ///////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// 


    


    //////////////////////////////////////////////////////////////// SELECTING A BODY TO TRACK ///////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


    int selectedBody = -1; // (sets it initially to none (which means the sun because its at 0, 0, 0) //
    
    /////////////////////////////////////////////////////////////////////// ORBIT LINES //////////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


    std::vector<std::vector<glm::vec3>> allOrbitPoints;
    for (int i = 0; i < 3; i++) { // your vector<const Elements*>
        allOrbitPoints.push_back(computeOrbitPoints(*elements[i], 0.0, 400, 1, AU_to_PX));
    }
    for (int i = 3; i < 4; i++) {
        allOrbitPoints.push_back(computeOrbitPoints(*elements[i], 0.0, 400, 3, AU_to_PX));
    }
    for (int i = 4; i < 5; i++) {
        allOrbitPoints.push_back(computeOrbitPoints(*elements[i], 0.0, 400, 12, AU_to_PX));
    }
    for (int i = 5; i < 6; i++) {
        allOrbitPoints.push_back(computeOrbitPoints(*elements[i], 0.0, 400, 30, AU_to_PX));
    }
    for (int i = 6; i < 7; i++) {
        allOrbitPoints.push_back(computeOrbitPoints(*elements[i], 0.0, 400, 80, AU_to_PX));
    }
    for (int i = 7; i < 8; i++) {
        allOrbitPoints.push_back(computeOrbitPoints(*elements[i], 0.0, 400, 155, AU_to_PX));
    }
    InitializeFlightPathBuffers(elements.size());
    UpdateFlightPaths(allOrbitPoints);

    // Meteor FlightPaths:

    ///////////////////////////////////////////////////////////////////////// RENDERING LOOP /////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


        /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window))
    {
        glClearColor(0.0f, 0.0f, 0.08f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        glfwPollEvents();

        //use the shader program
        glUseProgram(shaderProgram);

        ///////////////////////////////////////////////////////////////////// TIME /////////////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

        t_days += days_per_frame * timeFactor;
        double T = t_days / 36525.0; // time in centuries since J2000

        glfwGetFramebufferSize(window, &width, &height);
        float aspect = (float)width / (float)height;         //////ASPECT RATIO SO THAT CIRCLE DOESN'T TURN INTO AN ELLIPSE (MATCHES WITH SIZE OF WINDOW)////////


   ////////////////////////////////////////////////////// USER INPUT (CONTROLS) /////////////////////////////////////////////////////////////////////
   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


        if (input.buttons[BUTTON_LEFT_CLICK].is_down) {
            if (mouse_moved()) {

                float dx = sqrt(input.mouse_x * input.mouse_x) - sqrt(input.prev_mouse_x * input.prev_mouse_x);
                float dy = sqrt(input.mouse_y * input.mouse_y) - sqrt(input.prev_mouse_y * input.prev_mouse_y);

                dx /= width;
                dy /= height;

                camera_yaw -= dx * 1.f;
                camera_pitch += dy * 1.f;

                camera_pitch = glm::clamp(camera_pitch, -glm::half_pi<float>() + 0.1f, glm::half_pi<float>() - 0.1f);
            }
            input.prev_mouse_x = input.mouse_x;
            input.prev_mouse_y = input.mouse_y;
        }
        else {

            input.prev_mouse_x = input.mouse_x;
            input.prev_mouse_y = input.mouse_y;


        }
        if (input.scroll_y != 0.0f) {
            float zoom_factor = 1.01f; // 1% zoom per scroll tick

            // Exponential zoom: scroll up zooms in, scroll down zooms out
            camera_zoom *= pow(zoom_factor, -input.scroll_y);

            // Clamp to prevent inversion or disappearing
            if (camera_zoom < 0.0002f) camera_zoom = 0.0002f;
            if (camera_zoom > 10.0f) camera_zoom = 10.0f;

            // Reset scroll for the next frame
            input.scroll_y = 0.0f;

            camera_z = 3.0f / camera_zoom; // Adjust camera Z position based on zoom level
        }



        ////////////////////////////////////////////  DELTA TIME HAS TO BE CALC IN WHILE LOOP, AND ALSO THIS FIXES THE ASPECT RATIO STUFF ///////////////////////////////////////////////////////


        float currentFrame = glfwGetTime();  // returns time in seconds since glfwInit()
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        std::cout << timeFactor << "\n";
    

        glm::mat4 proj = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 20000.0f);
        glUniformMatrix4fv(locProj, 1, GL_FALSE, glm::value_ptr(proj));


        glm::vec3 eye;
        eye.x = camera_target.x + camera_z * cos(camera_pitch) * sin(camera_yaw);
        eye.y = camera_target.y + camera_z * sin(camera_pitch);
        eye.z = camera_target.z + camera_z * cos(camera_pitch) * cos(camera_yaw);
        glm::mat4 view = glm::lookAt(eye, camera_target, glm::vec3(0.0f, 0.1f, 0.0f));
        glUniformMatrix4fv(locView, 1, GL_FALSE, glm::value_ptr(view));



        glUniformMatrix4fv(locView, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(locProj, 1, GL_FALSE, glm::value_ptr(proj));


        ///////////////////////////////////////////////////////////////////// ZOOM AND CLICK TO FOCUS /////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

      // Normalizing the mouse position in 3d space //
        float mouse_x = (2.0f * input.mouse_x / width - 1.0f);
        float mouse_y = (1.0f - (2.0f * input.mouse_y) / height);


        glm::vec4 ray_clip(mouse_x, mouse_y, -1.0, 1.0);  // 4d vector that decides what vertexes are visible

        glm::vec4 ray_eye = glm::inverse(proj) * ray_clip; // undoes the projection matrix to get it back to eye space (relative to camera)

        ray_eye = glm::vec4(ray_eye.x, ray_eye.y, -1.0, 0.0); // ray from camera to mouse in eye space

        glm::vec3 ray_world = glm::normalize(glm::vec3(glm::inverse(view) * ray_eye));

        glm::vec3 ray_origin = eye;


        static bool click_started = false;
        static glm::vec2 click_start_pos;

        if (input.buttons[BUTTON_LEFT_CLICK].is_down) {
            click_started = true;
            click_start_pos = glm::vec2(input.mouse_x, input.mouse_y);
        }

        if (!input.buttons[BUTTON_LEFT_CLICK].is_down) {
            if (click_started) {
                glm::vec2 mouse_pos_dif = glm::vec2(input.mouse_x, input.mouse_y) - click_start_pos;
                if (glm::length(mouse_pos_dif) < 2.0f) {    // if the mouse hasn't moved much since the click started, it is a click, not a drag (so when you drag you dont select a body automatically)


                    for (int i = 0; i < bodies.size(); i++) {
                        glm::vec3 center(bodies[i].pos_x, bodies[i].pos_y, bodies[i].pos_z);
                        float radius = bodies[i].radius;

                        glm::vec3 oc = ray_origin - center;
                        float a = glm::dot(ray_world, ray_world);
                        float b = 2.0f * glm::dot(oc, ray_world);
                        float c = glm::dot(oc, oc) - radius * radius;
                        float discriminant = b * b - 4 * a * c; // quadratic formula to see if the ray intersects the sphere

                        if (discriminant >= 0) {
                            selectedBody = i;
                            camera_zoom = bodies[selectedBody].radius * 2.0f; // zoom to the body
                            break;
                        }
                    }

                }
            }


        }
        if (selectedBody >= 0) {
            camera_target = glm::vec3(bodies[selectedBody].pos_x, bodies[selectedBody].pos_y, bodies[selectedBody].pos_z);

        }


        if (input.buttons[BUTTON_UP].is_down && !input.buttons[BUTTON_UP].was_down) {
            timeFactor *= 2.0f;  // Double the speed
            if (timeFactor > 1024) {
                timeFactor = 1024;
            }
        }

        if (input.buttons[BUTTON_DOWN].is_down && !input.buttons[BUTTON_DOWN].was_down) {
            timeFactor *= 0.5f;  // Halve the speed
            if (timeFactor < 0.000976562) {
                timeFactor = 0.000976562;
            }
        }
        
        // Store button state for next frame
        input.buttons[BUTTON_UP].was_down = input.buttons[BUTTON_UP].is_down;
        input.buttons[BUTTON_DOWN].was_down = input.buttons[BUTTON_DOWN].is_down;


        if (input.buttons[BUTTON_UP].is_down && !input.buttons[BUTTON_UP].was_down) {
            timeFactor *= 2.0f;
            
        }

        if (input.buttons[BUTTON_RIGHT_CLICK].is_down && !input.buttons[BUTTON_RIGHT_CLICK].was_down)
        {
            float AlwaysZ = -ray_origin.z / ray_world.z;
            glm::vec3 spawnPos = ray_origin + ray_world * AlwaysZ; 
            spawnMeteor(meteors, spawnPos);
            
        }
        input.buttons[BUTTON_LEFT_CLICK].was_down = input.buttons[BUTTON_LEFT_CLICK].is_down;

     

        /////////////////////////////////////////////////////////////////////////// DRAWING THE SPHERES /////////////////////////////////////////////////////////////////////////
        /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

        // compute positions of all planets (AU -> pixels)
        for (size_t i = 0; i < bodies.size() - 2; i++) {
            double X, Y, Z;
            planet_pos_AU(*elements[i], T, X, Y, Z);

            bodies[i].pos_x = (float)(X * AU_to_PX);
            bodies[i].pos_y = (float)(Y * AU_to_PX);
            bodies[i].pos_z = (float)(Z * AU_to_PX);
        }



        for (Body& b : bodies) {
            glm::mat4 model = glm::mat4(1.0f); 
            model = glm::translate(model, glm::vec3(b.pos_x, b.pos_y, b.pos_z)); // translate to body's position
            model = glm::scale(model, glm::vec3(b.radius)); // scale to body's radius

            glUniformMatrix4fv(locModel, 1, GL_FALSE, glm::value_ptr(model));
            glUniform3f(locBaseColor, b.r, b.g, b.b); // colour
            if (&b == &bodies[9]) {
                glUniform1f(locemissionStrength, 1.5f); // make it bright
            }
            else {
                glUniform1f(locemissionStrength, 0.2f);
            }

            glBindVertexArray(VAO);

            //  Debug wireframe

     
            if (!indices.empty()) {
                glDrawElements(GL_TRIANGLES, (GLsizei)indices.size(), GL_UNSIGNED_INT, 0);
            }
     

            glBindVertexArray(0);
        }

        drawMeteors(meteors, VAO, indices, locModel, locBaseColor, locemissionStrength);


        DrawFlightPaths(bodies, locBaseColor, locModel);
        

        if (meteors.size() > 0) {
            calcGravMet(bodies, meteors, T);
            collisionDetection(bodies, meteors);
        }
       
            // --- set lighting uniforms ---
            glUniform3f(locLightPos, bodies[9].pos_x, bodies[9].pos_y, bodies[9].pos_z);
            glUniform3f(locViewPos, camera_yaw, camera_pitch, camera_z);


      
            /* Swap front and back buffers */
            glfwSwapBuffers(window);


        }

        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteBuffers(1, &EBO);

        glfwTerminate();
        return 0;
    }
