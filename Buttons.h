/// HONESTLY THIS SHITS CONFUSING, BUT IF YOU WANT TO ADD A USER INPUT FEATURE THAT USES BUTTONS ADD IT TO THIS AND THEN MAKE THE FUNCTION IN MAIN // 

#pragma once
#define BUTTONS_H

struct buttonState {
	bool is_down;
	bool changed;
	bool was_down;
};

enum {

	BUTTON_UP,
	BUTTON_DOWN,
	BUTTON_LEFT,
	BUTTON_RIGHT,

	BUTTON_LEFT_CLICK,
	BUTTON_RIGHT_CLICK,
	
	BUTTON_SCROLL_UP,
	BUTTON_SCROLL_DOWN,

	BUTTON_COUNT
};


struct Input {

	buttonState buttons[BUTTON_COUNT];

	bool mouse_left_down;
	bool mouse_left_changed;

	float mouse_x;
	float mouse_y;

	float prev_mouse_x;
	float prev_mouse_y;

	float scroll_x = 0.f;
	float scroll_y = 0.f;
	float scroll_y_accum = 0.f;
};


extern Input input;

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
void cursor_position_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
bool mouse_moved();
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
void reset_input();
