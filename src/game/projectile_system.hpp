#pragma once

#include "engine/ecs/system.hpp"
#include "engine/core/resource_manager.hpp"

#include "compounds.hpp"

#include <memory>
#include <queue>
#include <array>

class ProjectileSystem : public System {
public:
    void init(std::shared_ptr<std::queue<SpellData>> casted_spells,
              std::shared_ptr<ResourceManager> resource_manager
    );

    void update();

    void createSpellProjectiles();

private:
    void initProjectileResources();

    std::shared_ptr<std::queue<SpellData>> m_casted_spells;
    std::shared_ptr<ResourceManager> m_resource_manager;

    // Arrays will be indexed using SpellType enums
    static constexpr std::array<const char*, static_cast<std::size_t>(SpellType::count)> m_projectile_mesh_names{ {
        "ember",
    } };
    static constexpr std::array<const char*, static_cast<std::size_t>(SpellType::count)> m_projectile_shader_names{ {
        "spell",
    } };
};