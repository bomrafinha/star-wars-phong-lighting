# Architecture Overview

## Object Hierarchy (`include/Object.h`)

The scene uses object-oriented composition built on the abstract `Object` base class (`position`, `rotation`, `scale`, `draw(Shader&, glm::mat4)`):

- **Geometric primitives:** `Cube`, `Sphere`, `Cylinder`, `Hexagon`, `HexagonalPrism`, `Plate`, `TieWing`.
- **Composed models:**
  - `TieFighter` = 1 `Sphere` (cockpit) + 2 `Cube` (struts) + 2 `TieWing` (hexagonal wings).
  - `XWing` / `XWingClosed` = `Hexagon` + `HexagonalPrism` (cockpit/nose) + `Cylinder` (engines/cannons) + `Plate`/`Cube` (wings/tips) + `Sphere` (droid).

## Rendering Pipeline (`src/main.cpp`)

1. Creates the OpenGL 3.3 Core Profile window via `Application`.
2. Compiles `shaders/phong.vert` / `shaders/phong.frag` and loads textures from `assets/textures/`.
3. Each frame computes `deltaTime`, updates camera/light/aspect ratio, and uploads shader uniforms.
4. Draws the Death Star (`Sphere`), 4 `TieFighter`, 2 `XWing`, 1 `XWingClosed`, and auxiliary primitives.
5. Renders the procedural `Skybox` (`shaders/skybox.vert` / `shaders/skybox.frag`) with `GL_LEQUAL` and depth writes disabled.
