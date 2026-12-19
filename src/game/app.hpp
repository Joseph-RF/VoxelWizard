#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <future>
#include <chrono>
#include <utility>
#include <memory>

#include "engine/graphics/camera.hpp"
#include "engine/graphics/renderer.hpp"
#include "engine/core/glfwwindow_manager.hpp"
#include "engine/core/resource_manager.hpp"

#include "game/world/world_objects.hpp"
#include "game/world/world.hpp"

#include "player_system.hpp"
#include "physics_system.hpp"
#include "commandable_system.hpp"
#include "projectile_system.hpp"

#include "engine/core/types.hpp"

class App {
public:
    App(int window_x, int window_y);

    ~App();

    void run();

private:
    // Window properties
    int window_width;
    int window_height;
    std::unique_ptr<IWindowManager> window_manager;
    std::shared_ptr<EventManager> event_manager;

    // Timings
    float delta_time;
    float last_frame;

    // Mouse
    bool first_mouse_movement;
    bool mouse_pressed;
    glm::vec2 previous_mouse_pos;
    glm::vec2 current_mouse_pos;

    // Camera
    std::shared_ptr<Camera> camera;

    // Renderer
    Renderer renderer;

    // Resource Manager
    std::shared_ptr<ResourceManager> resource_manager;

    // Systems held by app
    std::shared_ptr<PlayerSystem> player_system;

    std::shared_ptr<PhysicsSystem> physics_system;
    std::shared_ptr<CommandableSystem> commandable_system;
    std::shared_ptr<ProjectileSystem> projectile_system;

    // World data
    World world;
    glm::vec2 world_centre_pos{ Voxel::WORLD_SIZE * Voxel::CHUNK_SIZE * Voxel::BLOCK_LENGTH / 2.f,
                                Voxel::WORLD_SIZE * Voxel::CHUNK_SIZE * Voxel::BLOCK_LENGTH / 2.f };
    ColumnPos current_column_pos{ 10, 10 };

    // Other game data
    std::shared_ptr<std::queue<SpellData>> casted_spells;

    // ----- Concurrency -----

    std::future<void> helper_thread;
    std::future_status helper_thread_status;

    // Initialising functions
    bool init();

    void initCoordinator();
    void initSystems();
    void initResources();
    void initWorld();
    void initEntities();

    // Updating functions
    void update();

    void processEvents();

    // Rendering functions
    void render();

    void renderImGUI();

    // Pseudo updating functions
    void processMouseMovement(const glm::vec2& mouse_position);

    void processScreenResize(float new_window_x, float new_window_y);

    // Test code
    void initSceneTEST();
};
