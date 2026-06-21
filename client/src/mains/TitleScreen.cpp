//
// Created by Hanzo on 6/2/2026.
//
module;
#include <GLFW/glfw3.h>
export module vgclient.mains.TitleScreen;

import vgclient.gui.Button;
import engine.resources.ResourceID;
import vgclient.render.Renderer;
#include "Input.hpp"

namespace mains {
    export class TitleScreen {
        gui::Button start_button;
        gui::Button exit_button;
        bool running = true;
        GLFWwindow* win;
        render::Renderer* renderer;
    public:
        TitleScreen(GLFWwindow* win, render::Renderer* rend) : win(win), renderer(rend), start_button(gui::Button(
                [this] {
                    running = false;
            },
            50, 50, 50, 50
            )),
        exit_button(gui::Button([this, win] {
                glfwSetWindowShouldClose(win, GLFW_TRUE);
                running = false;
            },
            50, 50, 50, 50
            ))
        {

            renderer->add_widget(&start_button);
            renderer->add_widget(&exit_button);
        }

        void run() {
            while (!glfwWindowShouldClose(win) && running) {
                glfwPollEvents();
                check_inputs();
                renderer->Render({}, {}, nullptr);
            }

            cleanup();
        }

        void check_inputs() {
            if (input::Input::is_key_down(win, GLFW_KEY_ENTER))
                running = false;
        }

        void cleanup() {
            renderer->remove_widget(&start_button);
            renderer->remove_widget(&exit_button);
        }
    };
}