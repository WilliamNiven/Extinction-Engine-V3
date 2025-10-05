// THIS IS WHERE THE BUTTONS ARE HANDLED AND DATA FROM STUFF LIKE MOUSE POS //

#include <GLFW/glfw3.h>
#include <iostream>
#include "Buttons.h"

Input input;

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) { 
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        input.buttons[BUTTON_LEFT_CLICK].is_down = (action == GLFW_PRESS);
        input.buttons[BUTTON_LEFT_CLICK].changed = true;
    }
    else if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        input.buttons[BUTTON_RIGHT_CLICK].is_down = (action == GLFW_PRESS);
        input.buttons[BUTTON_RIGHT_CLICK].changed = true;
	}
}

void cursor_position_callback(GLFWwindow * window, double xpos, double ypos) {
       
	input.prev_mouse_x = input.mouse_x;
	input.prev_mouse_y = input.mouse_y;
   
    input.mouse_x = xpos;
    input.mouse_y = ypos;
    }



bool mouse_moved() { 
	return (input.mouse_x != input.prev_mouse_x || input.mouse_y != input.prev_mouse_y); 
}




void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) { 
    
    input.scroll_y += yoffset * 10.f;  //scales mouse wheel
     
}


void reset_input() {
    for(int i = 0; i < BUTTON_COUNT; ++i) {
        input.buttons[i].changed = false;
    }
    input.scroll_x = 0.0f;
	input.scroll_y = 0.0f;
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_UP) {
        if (action == GLFW_PRESS) input.buttons[BUTTON_UP].is_down = true;
        if (action == GLFW_RELEASE) input.buttons[BUTTON_UP].is_down = false;
    }
    if (key == GLFW_KEY_DOWN) {
        if (action == GLFW_PRESS) input.buttons[BUTTON_DOWN].is_down = true;
        if (action == GLFW_RELEASE) input.buttons[BUTTON_DOWN].is_down = false;
    }
}
