# Arquitectura del Proyecto

## Jerarquía de Objetos (`include/Object.h`)

La escena utiliza composición orientada a objetos sobre la clase base abstracta `Object` (`position`, `rotation`, `scale`, `draw(Shader&, glm::mat4)`):

- **Primitivas geométricas:** `Cube`, `Sphere`, `Cylinder`, `Hexagon`, `HexagonalPrism`, `Plate`, `TieWing`.
- **Modelos compuestos:**
  - `TieFighter` = 1 `Sphere` (cabina) + 2 `Cube` (soportes) + 2 `TieWing` (alas hexagonales).
  - `XWing` / `XWingClosed` = `Hexagon` + `HexagonalPrism` (cabina/nariz) + `Cylinder` (motores/cañones) + `Plate`/`Cube` (alas/puntas) + `Sphere` (droide).

## Pipeline de Renderizado (`src/main.cpp`)

1. Crea la ventana OpenGL 3.3 Core Profile mediante `Application`.
2. Compila `shaders/phong.vert` / `shaders/phong.frag` y carga las texturas desde `assets/textures/`.
3. En cada frame calcula `deltaTime`, actualiza cámara/luz/relación de aspecto y envía los uniforms al shader.
4. Dibuja la Estrella de la Muerte (`Sphere`), 4 `TieFighter`, 2 `XWing`, 1 `XWingClosed` y primitivas auxiliares.
5. Renderiza la `Skybox` procedural (`shaders/skybox.vert` / `shaders/skybox.frag`) con `GL_LEQUAL` y escritura de profundidad deshabilitada.
