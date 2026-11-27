#include "commandable_system.hpp"

#include "engine/ecs/coordinator.hpp"
#include "game/components.hpp"

extern Coordinator g_coordinator;

void CommandableSystem::init(std::shared_ptr<std::queue<SpellData>> casted_spells) {
	m_casted_spells = casted_spells;
}

void CommandableSystem::update() {
	for (auto const& entity : m_entities) {
		Commandable caster = g_coordinator.getComponent<Commandable>(entity);
		if (!caster.state & Command::ATTACK) { continue; }

		// No longer firing once this is resolved, set attack state to zero
		caster.state &= ~Command::ATTACK;

		// Calculate where the spell will be launched from and the direction
		// Spells will launch from the caster's centre
		// TODO: Consider changing these depending on the spell
		Transform caster_transform = g_coordinator.getComponent<Transform>(entity);

		glm::vec3 spell_position = caster_transform.position;
		glm::vec3 spell_rotation = caster_transform.rotation;
		glm::vec3 spell_size = glm::vec3{ 1.0f, 1.0f, 1.0f };

		switch (caster.spell_type) {
		case SpellType::EMBER:
			// Insert ember spell caster logic here
			// For ember it will just be creating the projectile entity
			SpellData spell{
				{// Projectile
					Voxel::MAX_UINT8,
					SpellType::EMBER,
					entity,
					10.f,
					1e6
				},
				{// Transform
					spell_position,
					spell_rotation,
					spell_size
				},
				{// Rigid Body
					4.f,
					{0.f, 0.f, 0.f},
					{4.f, 0.f, 4.f},
					{0.f, 0.f, 0.f}
				}
			};
			m_casted_spells->push(spell);
		}
	}
}
