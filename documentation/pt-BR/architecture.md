# Arquitetura do Projeto

## Hierarquia de Objetos (`include/Object.h`)

A cena utiliza composição orientada a objetos sobre a classe base abstrata `Object` (`position`, `rotation`, `scale`, `draw(Shader&, glm::mat4)`):

- **Primitivas geométricas:** `Cube`, `Sphere`, `Cylinder`, `Hexagon`, `HexagonalPrism`, `Plate`, `TieWing`.
- **Modelos compostos:**
  - `TieFighter` = 1 `Sphere` (cockpit) + 2 `Cube` (hastes) + 2 `TieWing` (asas hexagonais).
  - `XWing` / `XWingClosed` = `Hexagon` + `HexagonalPrism` (cockpit/nariz) + `Cylinder` (motores/canhões) + `Plate`/`Cube` (asas/pontas) + `Sphere` (droide).

## Pipeline de Renderização (`src/main.cpp`)

1. Inicializa janela OpenGL 3.3 Core Profile via `Application`.
2. Compila `shaders/phong.vert` / `shaders/phong.frag` e carrega texturas de `assets/textures/`.
3. A cada frame calcula `deltaTime`, atualiza câmera/luz/aspect ratio e envia uniforms para o shader.
4. Desenha a Estrela da Morte (`Sphere`), 4 `TieFighter`, 2 `XWing`, 1 `XWingClosed` e primitivas auxiliares.
5. Renderiza a `Skybox` procedural (`shaders/skybox.vert` / `shaders/skybox.frag`) com `GL_LEQUAL` e escrita de profundidade desabilitada.
