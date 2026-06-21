//
// Created by Hanzo on 5/5/2026.
//

module;
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <enet/enet.h>

export module vgclient.player.LocalPlayer;

import engine.net.Network;
import engine.net.INetwork;
import engine.player.Player;
import engine;
import engine.world.Level;
import engine.player.interact.InteractionResult;
import net.MoveInput;
import engine.net.GamePlayNetworking;
import engine.world.BlockPos;
#include "Input.hpp"
import vgclient.camera.Camera;
#include "Blocks.hpp"

using namespace input;

namespace player {
    export class LocalPlayer : public Player {
    public:
        std::unique_ptr<camera::Camera> cam;
        LocalPlayer(glm::vec3 pos, GLFWwindow *win, net::INetwork* client, world::Level* level) : Player(pos, level, client), win(win), cam(std::make_unique<camera::Camera>(pos)) {

        }

        void move(glm::vec3 direction) {
            Player::move(direction);
            this->cam->pos = this->position;
        }

        void tick() {
            net::MoveInput packet = input;
            packet.tick = tickv++;
            this->move(GetMoveDirection(packet));
            net::Network::SendPacket(this->id, this->network, packet);
        }

        void update() {
            if (Input::first_mouse) {
                Input::lastX = Input::x;
                Input::lastY = Input::y;
                Input::first_mouse = false;
            }

            double delta_x = Input::x - Input::lastX;
            double delta_y = Input::y - Input::lastY;

            Input::lastX = Input::x;
            Input::lastY = Input::y;

            constexpr float sensitivity = 0.002f;

            cam->yaw += static_cast<float>(delta_x) * sensitivity;
            cam->pitch -= static_cast<float>(delta_y) * sensitivity;

            cam->pitch = std::clamp(
                cam->pitch,
                glm::radians(-89.0f),
                glm::radians(89.0f));

            cam->update_vectors();

            this->input.forward = 0;
            this->input.right = 0;
            this->input.up = 0;

            if (Input::is_key_down(win, GLFW_KEY_W)) {
                this->input.forward += 1;
            }
            if (Input::is_key_down(win, GLFW_KEY_S)) {
                this->input.forward -= 1;
            }
            if (Input::is_key_down(win, GLFW_KEY_A)) {
                this->input.right -= 1;
            }
            if (Input::is_key_down(win, GLFW_KEY_D)) {
                this->input.right += 1;
            }
            if (Input::is_key_down(win, GLFW_KEY_SPACE)) {
                this->input.up += 1;
            }
            if (Input::is_key_down(win, GLFW_KEY_LEFT_SHIFT) || Input::is_key_down(win, GLFW_KEY_RIGHT_SHIFT)) {
                this->input.up -= 1;
            }

            this->input.cam_for = cam->forward;

            auto* levell = dynamic_cast<world::Level*>(level);
            if (levell == nullptr) return;

            if (Input::is_mouse_button_down(win, GLFW_MOUSE_BUTTON_LEFT)) {
                auto hit = raycast(this->cam->pos, this->cam->forward, 5.0f, levell);
                net::BreakPacket packet;
                packet.pos = world::BlockPos {hit.x,hit.y,hit.z};
                level->set_block(hit.x, hit.y, hit.z, 0);
                //network->SendPacket(packet);
                net::Network::SendPacket(this->id, this->network, packet);
            }
            bool shift = glfwGetKey(win, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS;
            if (Input::is_mouse_button_down(win, GLFW_MOUSE_BUTTON_RIGHT)) {
                if (!shift) {
                    auto hit = raycast(this->cam->pos, this->cam->forward, 5.0f, levell);
                    auto pos = world::BlockPos {hit.x,hit.y,hit.z};
                    auto b_id = level->get_block(pos.x,pos.y,pos.z);
                    auto* block = block::Blocks::getBlock(b_id);
                    switch (block->use(levell, pos, this)) {
                        case player::interact::InteractionResult::SUCCESS : {
                            net::UsePacket packet;
                            packet.pos = pos;
                            //network->SendPacket(packet);
                            net::Network::SendPacket(this->id, this->network, packet);
                            break;
                        }
                        case interact::InteractionResult::FAIL :
                        case player::interact::InteractionResult::PASS : {
                            net::ItemUsePacket packet;
                            auto* current_item = this->inventory->get_current_item();
                            packet.item_id = current_item->intId;
                            net::Network::SendPacket(this->id, this->network, packet);

                            break;
                        }
                        default: std::cout <<"RAR\n";
                    }
                } else {
                    net::ItemUsePacket packet;
                    auto* current_item = this->inventory->get_current_item();
                    packet.item_id = current_item->intId;
                    net::Network::SendPacket(this->id, this->network, packet);
                }
            }
            //DebugLog(std::format(L"Input Forward: {}, Right: {}\n", this->input.forward, this->input.right));
        }

    private:
        GLFWwindow* win;
        net::MoveInput input {};
        uint32_t tickv = 0;

    };
}
