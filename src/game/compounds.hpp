#pragma once

#include "components.hpp"
#include "spell_types.hpp"

#include <unordered_map>

struct SpellData {
	Projectile projectile;
	Transform transform;
	RigidBody rigid_body;
};