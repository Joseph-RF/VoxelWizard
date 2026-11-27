#pragma once

#include "engine/ecs/system.hpp"
#include "game/components.hpp"

class PhysicsSystem : public System {
public:
    void init();

    void update(float dt);

private:
    void applyFriction(RigidBody& rigid_body);
};