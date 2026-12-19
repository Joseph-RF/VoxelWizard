#pragma once

#include "spell_types.hpp"

#include <array>

inline constexpr std::array<float, static_cast<std::size_t>(SpellType::count)> SPELL_BASE_SPEEDS = { {
	400.f, // EMBER
} };

inline constexpr std::array<glm::vec3, static_cast<std::size_t>(SpellType::count)> SPELL_BASE_SIZES = { {
	glm::vec3{1.0f, 1.0f, 1.0f}, // EMBER
} };