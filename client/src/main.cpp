import Vertex;

#include <combaseapi.h>
#include <d3d12.h>
#include <winerror.h>
#define UNICODE
#define _UNICODE
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <wingdi.h>
#include <winuser.h>
#include "pch.h"
#define TINYGLTF_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION

#include <tiny_gltf.h>

#include <GLFW/glfw3.h>
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>
#include <enet/enet.h>
#include "Input.hpp"

import vgclient.render.Renderer;

import vgclient.events.ClientEvents;
import engine.events.EventBus;
import vgclient.world.RenderChunk;
import engine;
#include "Blocks.hpp"
#include "resources.h"
import engine.entity.Entities;
import vgclient.world.ClientLevel;
import vgclient.net.NetworkClient;
import vgclient.textures.TextureLoader;
import net.Packets;
import engine.net.GamePlayNetworking;
import engine.world.ChunkPos;
import engine.mods.ModLoader;
import vgclient.mains.VoxelGame;

#pragma region Pre-Declarations
VOID InitializeVariables();
//VOID CreateWindowClass();
VOID InitializeWindow();
VOID InitializeCallbacks();
#pragma endregion

WCHAR               WindowClass[MAX_NAME_STRING];
WCHAR               WindowTitle[MAX_NAME_STRING];

INT                 WindowWidth;
INT                 WindowHeight;
HICON               hIcon;
HWND hwnd;
GLFWwindow* window;

bool quit;
bool fullscreen;

std::unique_ptr<render::Renderer> renderer;

std::vector<std::unique_ptr<world::RenderChunk>> chunks;

int main() {
    std::set_terminate(terminateHandler);
    enet_initialize();
    atexit(enet_deinitialize);
    InitializeVariables();
    InitializeWindow();
    InitializeCallbacks();
    std::unique_ptr<mains::VoxelGame> game = std::make_unique<mains::VoxelGame>(WindowWidth, WindowHeight, hwnd, window);
    game->run();
    return 0;
}

#pragma region Functions
VOID InitializeVariables() {
    LoadString(HINSTANCE(), IDS_PERGAMENAME, WindowTitle, MAX_NAME_STRING);
    LoadString(HINSTANCE(), IDS_WINDOWCLASS, WindowClass, MAX_NAME_STRING);

    WindowWidth = 1366;
    WindowHeight = 768;
    hIcon = LoadIcon(HINSTANCE(), MAKEINTRESOURCE(IDI_ICON1));
}

// VOID CreateWindowClass() {
//     WNDCLASSEX wcex;
//
//     wcex.cbSize = sizeof(WNDCLASSEX);
//     wcex.style = CS_HREDRAW | CS_VREDRAW;
//     wcex.cbClsExtra = 0;
//     wcex.cbWndExtra = 0;
//
//     wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
//     wcex.hbrBackground = (HBRUSH)GetStockObject(NULL_BRUSH);
//
//     wcex.hIcon = hIcon;
//     wcex.hIconSm = hIcon;
//
//     wcex.lpszClassName = WindowClass;
//     wcex.lpszMenuName = nullptr;
//
//     wcex.hInstance = HINSTANCE();
//
//     wcex.lpfnWndProc = WindowsProcess;
//
//     RegisterClassEx(&wcex);
// }
VOID InitializeWindow() {
    glfwInit();
    glfwDefaultWindowHints();
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, 1);
    glfwWindowHint(GLFW_VISIBLE, 1);
    glfwWindowHint(GLFW_DECORATED, 1);
    glfwWindowHint(GLFW_FOCUSED, 1);

    auto monitor = fullscreen ? glfwGetPrimaryMonitor() : nullptr;
    window = glfwCreateWindow(WindowWidth, WindowHeight, "VoxelGame", monitor, nullptr);
    if (!window)
    {
        throw std::runtime_error("Failed to create GLFW window");
    }
    hwnd = glfwGetWin32Window(window);
    if (!hwnd) {
        throw std::runtime_error("Failed to get HWND");
    }
}

VOID InitializeCallbacks() {
    glfwSetCursorPosCallback(window, [](GLFWwindow*, double x, double y) {
        input::Input::x = x;
        input::Input::y = y;
    });
    glfwSetKeyCallback(window, [](GLFWwindow*, int key, int scancode, int action, int mods) {
        switch (action) {
            case GLFW_PRESS:
                if (key == GLFW_KEY_ESCAPE) {
                    glfwSetWindowShouldClose(window, 1);
                }
                input::Input::keyDown(key);
                break;
            case GLFW_RELEASE:
                input::Input::keyUp(key);
                break;
        }
    });
    glfwSetMouseButtonCallback(window, [](GLFWwindow*, int button, int action, int mods) {
        switch (action) {
            case GLFW_PRESS:
                switch (button) {
                    case GLFW_MOUSE_BUTTON_LEFT: input::Input::leftDown = true; break;
                    case GLFW_MOUSE_BUTTON_RIGHT: input::Input::rightDown = true; break;
                }
                break;
            case GLFW_RELEASE:
                switch (button) {
                    case GLFW_MOUSE_BUTTON_LEFT: input::Input::leftDown = false; break;
                    case GLFW_MOUSE_BUTTON_RIGHT: input::Input::rightDown = false; break;
                }
                break;
        }
    });
}
#pragma endregion