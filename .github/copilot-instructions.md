# GitHub Copilot Instructions — Star Wars Phong Lighting

> Paridade com [`AGENTS.md`](../AGENTS.md). Leia também as instruções escopadas em `.github/instructions/`.

## Visão Geral
Cena 3D espacial de Star Wars em **C++14 + OpenGL 3.3 Core Profile** (GLFW, GLEW, GLM, `stb_image`) com **iluminação Phong** interativa (ambiente, difusa e especular) e skybox procedural.

## Estrutura
- `src/` — implementação C++ (`main.cpp`, geometrias, naves, `Application`, `Skybox`, `Texture`, `stb_image`).
- `include/` — cabeçalhos e `stb_image.h`.
- `shaders/` — `phong.vert`, `phong.frag`, `skybox.vert`, `skybox.frag`.
- `assets/textures/` — texturas ativas carregadas em runtime.
- `documentation/` — `specifications/project-specification.pdf`, `pt-BR/`, `en/`, `es/`, `images/`.

## Invariantes Técnicos
- Todas as geometrias iluminadas devem usar **8 floats por vértice**: `location 0` posição (3), `location 1` normal (3), `location 2` UV (2), stride `8 * sizeof(float)`.
- No vertex shader, transformar normais com `mat3(transpose(inverse(model))) * aNormal`.
- Passar ângulos para `glm::rotate` sempre com `glm::radians(angle)`. Nunca escalar a matriz identidade inteira com `glm::mat4(1.0f) * s`.
- Manter caminhos relativos (`shaders/...`, `assets/textures/...`) e suporte multiplataforma (Linux e Windows).

## Build e Verificação
- Linux: `make`, `make debug`, `make run`, `make clean`.
- Windows (MinGW): `mingw32-make`.
- CMake: `cmake -B build && cmake --build build`.
- CI: `.github/workflows/build.yml` (`ubuntu-latest` + `windows-latest`).

## Convenções
- UTF-8 sem BOM, `LF`, zero caminhos absolutos nos arquivos do repositório.
- Commits: `Fixed #<numeroDaIssue> - yyyymmdd_hhmm` ou `yyyymmdd_hhmm`.
- Versionamento: `anosDoProjeto.mêsDoRelease.númeroDoRelease` (tag `v*`).
- Documentação trilíngue (`README.md`, `README.pt-BR.md`, `README.es.md`) com badges `style=plastic`.
