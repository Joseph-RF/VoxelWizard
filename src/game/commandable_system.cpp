#include "commandable_system.hpp"

#include "engine/ecs/coordinator.hpp"
#include "game/components.hpp"

extern Coordinator g_coordinator;

void CommandableSystem::init(std::shared_ptr<std::queue<SpellData>> casted_spells) {
	m_casted_spells = casted_spells;
}

void CommandableSystem::update() {
	for (auto const& entity : m_entities) {

		// Updates general to all commandable entities
	}
}
