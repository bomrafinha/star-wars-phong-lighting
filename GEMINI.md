# GEMINI.md

Siga integralmente [AGENTS.md](./AGENTS.md) como fonte única de instruções deste repositório.

## Resumo Crítico
- **Stack:** C++14, OpenGL 3.3 Core Profile, GLFW, GLEW, GLM, `stb_image` (Linux e Windows).
- **Layout de vértice:** sempre 8 floats (`pos(3) + normal(3) + uv(2)`), stride `8 * sizeof(float)`.
- **Shaders & assets:** caminhos relativos `shaders/` e `assets/textures/` a partir da raiz.
- **Build real:** `make` / `mingw32-make` / `cmake -B build && cmake --build build`.
- **Documentação:** `README.md` (EN), `README.pt-BR.md`, `README.es.md` com badges `style=plastic` e links relativos.
- **Versionamento & commits:** `anosDoProjeto.mêsDoRelease.númeroDoRelease`; commits `yyyymmdd_hhmm` (ou `Fixed #<id> - yyyymmdd_hhmm`).
