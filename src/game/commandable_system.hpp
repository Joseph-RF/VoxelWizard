#pragma once

#include "engine/ecs/system.hpp"

#include "compounds.hpp"

#include <memory>
#include <queue>

class CommandableSystem : public System {
public:
    void init(std::shared_ptr<std::queue<SpellData>> casted_spells);

    void update();

private:
    std::shared_ptr<std::queue<SpellData>> m_casted_spells;
};