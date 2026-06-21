//
// Created by Hanzo on 6/3/2026.
//
module;
#include <GLFW/glfw3.h>
export module vgclient.mains.WorldSelectScreen;

import vgclient.gui.Button;
import engine.resources.ResourceID;
import vgclient.render.Renderer;
#include "Input.hpp"

namespace mains {
    export class WorldSelectScreen {
        gui::Button enter_button;
        bool running = true;
        GLFWwindow* win;
        render::Renderer* renderer;
        std::string world_path;
    public:
        WorldSelectScreen(render::Renderer* rend, GLFWwindow* win) : renderer(rend), win(win), enter_button(gui::Button([this] {
                world_path = "default";
            },
            50, 50, 50, 50)) {

            renderer->add_widget(&enter_button);
        }

        void run() {
            if (!glfwWindowShouldClose(win) && running) {
                check_inputs();
                glfwPollEvents();
                renderer->Render({}, {}, nullptr);
            }

            cleanup();
        }

        void cleanup() {
            renderer->remove_widget(&enter_button);
        }

        void check_inputs() {
            if (input::Input::is_key_down(win, GLFW_KEY_ENTER))
                running = false;
        }
    };
}