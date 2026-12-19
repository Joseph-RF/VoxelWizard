# Voxel Wizard (OpenGL)

## About The Project

A descendent of my ongoing InfiniteVoxelTerrain project, Voxel Wizard will be a 2.5 Iso Voxel game about a wizard
fighting off hordes of monsters and other wizards?

Currently a work in progress...

This project features a detailed Change Log to keep track of the things that will be added and serves me to 
be able to reflect on the changes the project goes through.

<img src="GitHubAssets/Version-0_1_2.png" alt="Image of voxel terrain." width="750"/>
1. Perlin Noise Generated terrain showing how block data is rendered.
<img src="GitHubAssets/Version-0_3_0.png" alt="Image of voxel terrain." width="750"/>
2. Featureless terrain with a placeholder model for The Wizard (a.k.a the player) firing small projectiles.

## Built With

This project was built with the following third party dependencies:

* [OpenGL](https://www.opengl.org/)
* [DearImGui](https://github.com/ocornut/imgui)
* [GLM](https://glm.g-truc.net/0.9.9/index.html)
* [GLFW](https://www.glfw.org/)
* [Glad](https://github.com/premake-libs/glad?tab=readme-ov-file)
* [stb](https://github.com/nothings/stb)
* [FastNoiseLite](https://github.com/Auburn/FastNoiseLite)

## Building Instructions

#### Building Requirements:
* CMake
* C++ Compiler

For Windows:
```bash
git clone https://github.com/Joseph-RF/VoxelWizard.git
cd VoxelWizard
mkdir build
cd .\build\
cmake ..
cmake --build .
```

### AI Usage in This Project:

As per the AI disclaimer found in my [GitHub page](https://joseph-rf.github.io/), I will detail
the extent to which I have used LLMs in this project.

* Finding sources for topics I was/am uncertain in. This is how I found the Simply ECS mentioned
below.
* Explaining concepts I was/am unfamiliar with
* Information on best practices and naming conventions for certain aspects of the project such
as function naming or file structure.

## Sources:

* [Voxel World Optimisations](https://vercidium.com/blog/voxel-world-optimisations/)
Vericidium article on general optimisations for voxel engine
* [Let's Make a Voxel Engine](https://sites.google.com/site/letsmakeavoxelengine/home?authuser=0)
* [Meshing in a Minecraft Game](https://0fps.net/2012/06/30/meshing-in-a-minecraft-game/)
More optimisations
* [Voxel Engine in a Weekend](https://daymare.net/blogs/voxel-engine-in-a-weekend/)
Article for getting started on a voxel engine. At the end of the article there are a lot of
pointers on how to improve it
* [General Youtube Search for optimisations](https://www.youtube.com/results?search_query=voxel+engine+optimisations)
* [I Optimised My Game Engine Up To 12000 FPS](https://www.youtube.com/watch?v=40JzyaOYJeY)
* [Perlin Noise: A Procedural Generation Algorithm](https://rtouti.github.io/graphics/perlin-noise-algorithm)
* [A Simple Entity Component System (ECS) (C++)](https://austinmorlan.com/posts/entity_component_system/)
* [Game Programming](https://davechurchill.ca/teaching/)