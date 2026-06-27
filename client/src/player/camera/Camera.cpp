//
// Created by Hanzo on 4/11/2026.
//

module;
#include <glm/glm.hpp>
#include <glm/ext/matrix_transform.hpp>

export module vgclient.camera.Camera;

import engine;
import std;


namespace player::camera {
    export class Camera {
    public:
        glm::vec3 pos;
        glm::vec3 forward;
        glm::vec3 up;
        float pitch = 0.0f;
        float yaw = 0.0f;
        inline Camera(glm::vec3 pos) : pos(pos), forward({0.0f, 0.0f, 1.0f}), up({0.0f,1.0f,0.0f}) {}
        inline Camera(float x, float y, float z) : Camera(glm::vec3{x,y,z}) {}
        inline ~Camera() = default;

        void update_vectors() {
            forward.x = cos(pitch) * cos(yaw);
            forward.y = sin(pitch);
            forward.z = cos(pitch) * sin(yaw);
            forward = glm::normalize(forward);
            auto right = glm::normalize(glm::cross({0.0f,1.0f,0.0f}, forward));
            up = glm::cross(forward, right);
            std::println("Forward X: {}, Y: {}, Z: {}", forward.x, forward.y, forward.z);
        }

        [[nodiscard]] glm::mat4 getViewMatrix() const {
            const glm::vec3& eye = pos;
            const glm::vec3& dir = forward;
            glm::vec3 target = eye + dir;

            // std::println("eye: {}, {}, {}", eye.x, eye.y, eye.z);
            // std::println("dir: {}, {}, {}", dir.x, dir.y, dir.z);
            // std::println("target: {}, {}, {}", target.x, target.y, target.z);
            // std::println("up: {}, {}, {}", up.x, up.y, up.z);

            return glm::lookAtLH(eye, target, up);
        }
    };
}
