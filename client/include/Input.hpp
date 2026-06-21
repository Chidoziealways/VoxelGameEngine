//
// Created by Hanzo on 4/10/2026.
//
#include <GLFW/glfw3.h>

import engine;

namespace input {
    class Input {
    public:
        inline static bool keys[512] = {};
        inline static double x = 0, y = 0, lastX = 0, lastY = 0;
        inline static bool leftDown = false;
        inline static bool rightDown = false;
        inline static bool first_mouse = true;

        static inline void keyDown(unsigned int key) {

        }

        static inline void keyUp(unsigned int key) {

        }

        static inline bool is_key_down(GLFWwindow* wind, unsigned int key) {
           return glfwGetKey(wind, key);
        }

        static inline bool is_mouse_button_down(GLFWwindow* wind, unsigned int key) {
            return glfwGetMouseButton(wind, key);
        }
    };
}
