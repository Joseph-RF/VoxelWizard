#include "player_system.hpp"

#include "engine/ecs/coordinator.hpp"
#include "game/components.hpp"
#include "game/spell_stats.hpp"

#include <glm/gtc/matrix_transform.hpp>

#include <iostream>

extern Coordinator g_coordinator;

void PlayerSystem::init(std::shared_ptr<Camera> camera,
						std::shared_ptr<std::queue<SpellData>> casted_spells,
						std::shared_ptr<ResourceManager> resource_manager) {
	m_camera = camera;
	m_casted_spells = casted_spells;
	m_resource_manager = resource_manager;

	initPlayerResources();
	initPlayerData();
}

void PlayerSystem::push_action(Action action) {
	m_actions.push(action);
}

void PlayerSystem::update(const glm::vec2& mouse_position) {

	glm::vec3 player_pos = g_coordinator.getComponent<Transform>(m_player).position;

	// Update mouse world position for y = 0
	m_mouse_world_position = m_camera->windowToWorldCoords(mouse_position);

	setTargetOrientation(mouse_position);

	executeActions();
}

void PlayerSystem::initPlayerResources() {
	m_resource_manager->createMeshFromObj(m_player_mesh_name, MODELS_PATH "wizardplaceholder.obj");
	m_resource_manager->createShader(
		m_player_shader_name,
		SHADERS_PATH "player_vshader.glsl",
		SHADERS_PATH "player_fshader.glsl", 
		""
	);

	// Bind the UBOs
	m_resource_manager->bindUBOToShader("player", "Matrices");
	m_resource_manager->bindUBOToShader("player", "Lighting");
}

void PlayerSystem::initPlayerData() {
	m_player = g_coordinator.createEntity();

	g_coordinator.addComponent<Transform>(m_player,
		Transform{
			{0.0f, 2.f, 0.0f},
			{0.0f, 0.0f, 0.0f},
			{1.0f, 1.0f, 1.0f}
		}
	);

	g_coordinator.addComponent<Renderable>(m_player,
		Renderable{
			m_resource_manager->getMeshID(m_player_mesh_name),
			m_resource_manager->getShaderID(m_player_shader_name)
		}
	);

	g_coordinator.addComponent<RigidBody>(m_player,
		RigidBody{
			{0.f},
			{0.f, 0.f, 0.f},
			{0.f, 0.f, 0.f},
			{0.f, 0.f, 0.f}
		}
	);

	g_coordinator.addComponent<Controllable>(m_player, Controllable{ 250.f });

	g_coordinator.addComponent<Commandable>(m_player,
		Commandable{
			0b00000000,
			SpellType::EMBER
		}
	);

	m_camera->setTargetEntity(m_player);
}

void PlayerSystem::setTargetOrientation(const glm::vec2& mouse_position) {
	// Have the player face where the mouse is

	// Assume that entities have zero rotation around y axis when they are facing in +x direction
	// Will call this "north"
	glm::vec3 north = glm::vec3(1, 0, 0);

	auto& transform = g_coordinator.getComponent<Transform>(m_player);

	glm::vec3 entity_to_mouse = m_mouse_world_position - transform.position;
	entity_to_mouse = glm::vec3(entity_to_mouse.x, 0, entity_to_mouse.z);

	float denom = glm::length(north) * glm::length(entity_to_mouse);
	float angle = glm::acos(glm::dot(north, entity_to_mouse) / denom);

	// Check to see which way the angle winds
	if (glm::cross(north, entity_to_mouse).y < 0) {
		transform.rotation.y = 2 * glm::pi<float>() - angle;
	}
	else {
		transform.rotation.y = angle;
	}
}

void PlayerSystem::executeActions() {
	glm::vec3 camera_view = m_camera->front - m_camera->pos;
	glm::vec3 camera_up = m_camera->world_space_up;

	// Determine forward and right directions
	glm::vec3 forward = glm::normalize(glm::vec3(camera_view.x, 0.f, camera_view.z));
	glm::vec3 right = glm::normalize(glm::cross(forward, camera_up));

	glm::vec3 net_velocity(0.f, 0.f, 0.f);

	Commandable& caster = g_coordinator.getComponent<Commandable>(m_player);

	while (!m_actions.empty()) {
		switch (m_actions.front()) {
		case Action::MOVE_FORWARD:
			net_velocity += forward;
			break;
		case Action::MOVE_BACKWARD:
			net_velocity -= forward;
			break;
		case Action::MOVE_LEFT:
			net_velocity -= right;
			break;
		case Action::MOVE_RIGHT:
			net_velocity += right;
			break;
		case Action::L_CLICK:
			// For now, will assume L_CLICK results in attacking
			caster.state |= Command::ATTACK;
			executeAttack();
			break;
		}
		m_actions.pop();
	}

	float net_speed = glm::length(net_velocity);
	if (net_speed > Voxel::SMALL_AMOUNT) {
		net_velocity = glm::normalize(net_velocity);
	}
	else {
		net_velocity = glm::vec3(0.f, 0.f, 0.f);
	}

	RigidBody& rigid_body = g_coordinator.getComponent<RigidBody>(m_player);
	Controllable& controllable = g_coordinator.getComponent<Controllable>(m_player);

	rigid_body.velocity_from_input = net_velocity * controllable.input_speed;
}

void PlayerSystem::executeAttack() {
	Commandable& caster = g_coordinator.getComponent<Commandable>(m_player);

	if (!(caster.state & Command::ATTACK)) { return; }

	// No longer firing once this is resolved, set attack state to zero
	caster.state &= ~Command::ATTACK;

	// Calculate where the spell will be launched from and the direction
	Transform caster_transform = g_coordinator.getComponent<Transform>(m_player);
	glm::vec3 caster_position = caster_transform.position;

	// Spells will emergy from caster's position for now
	glm::vec3 spell_position = caster_transform.position;
	glm::vec3 spell_rotation = caster_transform.rotation;

	switch (caster.active_spell) {
	case SpellType::EMBER:
		std::size_t spell_stats_index = static_cast<std::size_t>(caster.active_spell);

		float spell_speed = SPELL_BASE_SPEEDS[spell_stats_index];
		glm::vec3 spell_size = SPELL_BASE_SIZES[spell_stats_index];

		glm::mat4 rotation = glm::rotate(glm::mat4(1.0f), caster_transform.rotation.y, glm::vec3(0.f, 1.0f, 0.0f));
		glm::vec3 spell_velocity = spell_speed * glm::mat3(rotation) * glm::vec3(1.0f, 0.f, 0.f);

		SpellData spell{
			{// Projectile
				Voxel::MAX_UINT8,
				SpellType::EMBER,
				m_player,
				10.f,
				1e6
			},
			{// Transform
				spell_position,
				spell_rotation,
				spell_size
			},
			{// Rigid Body
				spell_speed,
				{0.f, 0.f, 0.f},
				spell_velocity,
				{0.f, 0.f, 0.f}
			}
		};
		m_casted_spells->push(spell);
		break;
	}
}
