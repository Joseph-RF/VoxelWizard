#pragma once

#include "engine/ecs/system.hpp"

#include "engine/input/events.hpp"
#include "engine/graphics/camera.hpp"
#include "engine/core/resource_manager.hpp"

#include "game/compounds.hpp"

#include <glm/glm.hpp>

#include <memory>

class PlayerSystem {
public:
    void init(std::shared_ptr<Camera> camera, 
              std::shared_ptr<std::queue<SpellData>> casted_spells,
              std::shared_ptr<ResourceManager> resource_manager
    );

    void push_action(Action action);

    void update(const glm::vec2& mouse_position);

private:
    void initPlayerResources();
    void initPlayerData();

    void setTargetOrientation(const glm::vec2& mouse_position);
    void executeActions();

    void executeAttack();

    Entity m_player;
    const char* m_player_mesh_name = "player";
    const char* m_player_shader_name = "player";

    glm::vec3 m_mouse_world_position{}; // For y = 0

    std::shared_ptr<Camera> m_camera;
    std::shared_ptr<std::queue<SpellData>> m_casted_spells;
    std::shared_ptr<ResourceManager> m_resource_manager;
    std::queue<Action> m_actions{};
};