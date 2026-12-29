# AGENTS.md — Star Wars Phong Lighting

> **Arquivos de apoio** = governança, instruções, regras, skills, workflows e configurações de IA mantidos na raiz, `.github/`, `.agents/` e `.vscode/`.

## Visão Geral
Aplicação gráfica 3D em **C++14 + OpenGL 3.3 Core Profile** (GLFW, GLEW, GLM, `stb_image`) que renderiza uma cena espacial de Star Wars (Estrela da Morte, TIE Fighters, X-Wings e primitivas) com **iluminação Phong** interativa (ambiente, difusa e especular) e skybox procedural.

## Topologia e Caminhos
- `src/` — implementação C++ (`main.cpp`, primitivas geométricas, naves, `Application`, `Shader`/`Texture`/`Skybox`).
- `include/` — cabeçalhos públicos e `stb_image.h`.
- `shaders/` — shaders GLSL 330 core (`phong.vert`, `phong.frag`, `skybox.vert`, `skybox.frag`).
- `assets/textures/` — texturas carregadas em tempo de execução (caminhos relativos à raiz do projeto).
- `documentation/` — especificações (`specifications/project-specification.pdf`), guias (`pt-BR/`, `en/`, `es/`) e imagens (`images/`).
- `build/` — saída de compilação (ignorada pelo Git).

**Fontes de verdade:** código em `src/`, `include/` e `shaders/` + especificação original em `documentation/specifications/project-specification.pdf`.

## Invariantes Técnicos (Não Quebrar)
- **Layout de vértice obrigatório (8 floats / stride `8 * sizeof(float)`):**
  - `location 0`: posição (`vec3`, offset `0`)
  - `location 1`: normal (`vec3`, offset `3 * sizeof(float)`)
  - `location 2`: coordenadas de textura (`vec2`, offset `6 * sizeof(float)`)
- **Matriz normal no vertex shader:** sempre `mat3(transpose(inverse(model))) * aNormal` para preservar perpendicularidade sob escala não-uniforme.
- **Ângulos em GLM:** `glm::rotate` exige radianos (`glm::radians(angle)`). Nunca multiplique a matriz identidade inteira por um escalar (`glm::mat4(1.0f) * s` altera `w`).
- **Execução:** rodar o binário a partir da **raiz do repositório** (ou garantir cópia de `shaders/` e `assets/` ao lado do executável via CMake).

## Build e Verificação (Comandos Reais)
- **Linux (`make`):**
  - Release: `make`
  - Debug: `make debug`
  - Run: `make run`
  - Clean: `make clean`
- **Windows (`MinGW`):** `mingw32-make` (alvos `debug`, `clean`).
- **CMake (multiplataforma):** `cmake -B build && cmake --build build`.
- **CI:** `.github/workflows/build.yml` compila em `ubuntu-latest` e `windows-latest`.

## Convenções do Repositório
- **Idioma e codificação:** UTF-8 sem BOM, fim de linha `LF`, caminhos relativos com `/` em todos os docs e configs.
- **Documentação:** paridade obrigatória entre `README.md` (EN), `README.pt-BR.md` (PT-BR) e `README.es.md` (ES); badges exclusivamente `style=plastic`.
- **Git:** leitura liberada; mutações (`commit`, `push`, alterações no GitHub) somente quando solicitadas ou confirmadas.
- **Convenção de commits:** `Fixed #<numeroDaIssue> - yyyymmdd_hhmm` para issues; `yyyymmdd_hhmm` para commits avulsos/manutenção.
- **Versionamento:** `anosDoProjeto.mêsDoRelease.númeroDoRelease` (ex.: `1.12.1` / tag `v1.12.1`).
- **Limites:** não versionar binários (`build/`), arquivos de IDE legados (`.depend`, `.layout`) ou segredos. Zero caminhos absolutos de máquina nos arquivos de apoio.

## Mapa de Apoio
- **Instruções escopadas:** `.github/instructions/` ↔ `.agents/rules/` (`cpp-opengl`, `documentation`).
- **Skills compartilhadas:** `.github/skills/build-and-verify/SKILL.md` (vinculada via `.agents/skills.json`).
