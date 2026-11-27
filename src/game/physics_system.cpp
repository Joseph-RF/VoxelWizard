#include "physics_system.hpp"

#include "engine/ecs/coordinator.hpp"

extern Coordinator g_coordinator;

void PhysicsSystem::init() {
}

void PhysicsSystem::update(float dt) {
	for (auto const& entity : m_entities) {
		Transform& transform = g_coordinator.getComponent<Transform>(entity);
		RigidBody& rigid_body = g_coordinator.getComponent<RigidBody>(entity);

		// Update velocity
		rigid_body.velocity += rigid_body.acceleration * dt;

		// Apply friction to the velocity
		applyFriction(rigid_body);

		// Update position
		transform.position += rigid_body.velocity * dt + rigid_body.velocity_from_input * dt;
	}
}

void PhysicsSystem::applyFriction(RigidBody& rigid_body) {

	static constexpr float FRICTION = 1.0f;

	float speed = glm::length(rigid_body.velocity);
	if (speed <= rigid_body.natural_speed) { return; }

	glm::vec3 normalised_velocity = rigid_body.velocity / speed;

	rigid_body.velocity -= FRICTION * normalised_velocity;
}
