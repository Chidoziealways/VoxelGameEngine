//
// Created by Hanzo on 5/26/2026.
//
module;
#include <glm/glm.hpp>
export module net.MoveInput;

import std;
#include "DirectXMath.h"

using namespace DirectX;

namespace net {
    export struct MoveInput {
         uint32_t tick = 0;

        float forward = 0.0f;
        float right = 0.0f;
        float up = 0.0f;

        float yaw = 0.0f;
        float pitch = 0.0f;

        glm::vec3 cam_for {};

        bool jump = false;
        bool sprint = false;
        bool crouch = false;

        inline bool isMoving() const {
            return forward != 0.0f || right != 0.0f || up != 0.0f;
        }
    };
}
