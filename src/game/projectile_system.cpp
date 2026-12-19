#include "projectile_system.hpp"

#include "engine/ecs/coordinator.hpp"
#include "game/components.hpp"

extern Coordinator g_coordinator;

void ProjectileSystem::init(std::shared_ptr<std::queue<SpellData>> casted_spells,
						    std::shared_ptr<ResourceManager> resource_manager) {
	m_casted_spells = casted_spells;
	m_resource_manager = resource_manager;

    initProjectileResources();
}

void ProjectileSystem::update() {
	///////////////////////////////////////////////////////////////
	//             SPELL PROJECTILE CREATION CHECK               //
	///////////////////////////////////////////////////////////////

    // TODO: Queue spell projectile creation. Only once the Templated
    // creation queues have been added to coordinator

    ///////////////////////////////////////////////////////////////
    //             SPELL PROJECTILE DELETION CHECK               //
    ///////////////////////////////////////////////////////////////

    for (const Entity& entity : m_entities) {
        Projectile projectile = g_coordinator.getComponent<Projectile>(entity);

        if (projectile.life_left < 0 || projectile.punch_through < 0) {
            g_coordinator.queueDeletion(entity);
        }
    }
}

void ProjectileSystem::createSpellProjectiles() {
    while (!m_casted_spells->empty()) {
        Entity projectile = g_coordinator.createEntity();
        SpellData data = m_casted_spells->front();

        g_coordinator.addComponent<Transform>(projectile, data.transform);

        // Using spell type enum to index into lookups
        std::size_t lookup_index = static_cast<std::size_t>(data.projectile.spell_type);

        g_coordinator.addComponent<Renderable>(projectile,
            Renderable{
                m_resource_manager->getMeshID(m_projectile_mesh_names[lookup_index]),
                m_resource_manager->getShaderID(m_projectile_shader_names[lookup_index])
            }
        );

        g_coordinator.addComponent<RigidBody>(projectile, data.rigid_body
        );

        g_coordinator.addComponent<Projectile>(projectile, data.projectile);

        m_casted_spells->pop();
    }
}

void ProjectileSystem::initProjectileResources() {
    ///////////////////////////////////////////////////////////////
    //             SPELL PROJECTILE SHADER LOAD                  //
    ///////////////////////////////////////////////////////////////
    m_resource_manager->createShader("spell", SHADERS_PATH "player_vshader.glsl", SHADERS_PATH "player_fshader.glsl", "");
    m_resource_manager->bindUBOToShader("spell", "Matrices");
    m_resource_manager->bindUBOToShader("spell", "Lighting");

    ///////////////////////////////////////////////////////////////
    //             SPELL PROJECTILE MESH LOAD                    //
    ///////////////////////////////////////////////////////////////
    m_resource_manager->createMeshFromObj("ember", MODELS_PATH "ember.obj");
}
