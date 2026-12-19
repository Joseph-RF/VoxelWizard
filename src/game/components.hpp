#pragma once

#include "game/spell_types.hpp"

#include <glm/glm.hpp>

using Entity = std::uint32_t;
using CommandState = std::uint8_t;
enum Command : uint8_t {
    MOVE   = 0b00000001,
    ATTACK = 0b00000010
};

struct Transform {
    glm::vec3 position;
    glm::vec3 rotation;
    glm::vec3 scale;
};

struct Renderable {
    uint16_t mesh_id;
    uint16_t shader_id;
};

struct RigidBody {
    float natural_speed;
    glm::vec3 velocity_from_input;
    glm::vec3 velocity;
    glm::vec3 acceleration;
};

struct Controllable {
    float input_speed;
};

struct Commandable {
    CommandState state;
    SpellType active_spell;
};

struct Projectile {
    uint8_t punch_through;
    SpellType spell_type;
    Entity caster;
    float damage;
    float life_left;
};