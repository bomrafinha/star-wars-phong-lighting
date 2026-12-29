<p align="center">
  <a href="README.md"><img src="https://img.shields.io/badge/English-EN-0052CC?style=plastic" alt="English" /></a>
  <img src="https://img.shields.io/badge/Idioma-Portugu%C3%AAs%20(Atual)-009C3B?style=plastic" alt="Português (Brasil)" />
  <a href="README.es.md"><img src="https://img.shields.io/badge/Espa%C3%B1ol-ES-AA151B?style=plastic" alt="Español" /></a>
</p>

<h1 align="center">Star Wars Phong Lighting</h1>

<p align="center">
  Cena espacial 3D interativa de Star Wars com <strong>iluminação Phong</strong> em tempo real (ambiente, difusa e especular), movimentação dinâmica da luz e câmera livre em C++14 e OpenGL 3.3 Core Profile.
</p>

<p align="center">
  <a href="https://github.com/bomrafinha/star-wars-phong-lighting/releases">
    <img src="https://img.shields.io/github/v/release/bomrafinha/star-wars-phong-lighting?style=plastic&color=brightgreen" alt="Release" />
  </a>
  <a href="https://github.com/bomrafinha/star-wars-phong-lighting/actions/workflows/build.yml">
    <img src="https://img.shields.io/github/actions/workflow/status/bomrafinha/star-wars-phong-lighting/build.yml?style=plastic&logo=githubactions&logoColor=white&label=CI" alt="CI" />
  </a>
  <a href="https://github.com/bomrafinha/star-wars-phong-lighting/commits/master">
    <img src="https://img.shields.io/github/last-commit/bomrafinha/star-wars-phong-lighting?style=plastic&color=blue" alt="Último Commit" />
  </a>
  <a href="https://github.com/bomrafinha/star-wars-phong-lighting/stargazers">
    <img src="https://img.shields.io/github/stars/bomrafinha/star-wars-phong-lighting?style=plastic&color=yellow" alt="Stars" />
  </a>
  <a href="https://github.com/bomrafinha/star-wars-phong-lighting/issues">
    <img src="https://img.shields.io/github/issues/bomrafinha/star-wars-phong-lighting?style=plastic&color=orange" alt="Issues" />
  </a>
  <img src="https://img.shields.io/badge/Status-Active-brightgreen?style=plastic" alt="Status: Active" />
  <img src="https://img.shields.io/badge/Academic-UCS-purple?style=plastic" alt="Acadêmico: UCS" />
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C++-14-%2300599C?style=plastic&logo=cplusplus&logoColor=white" alt="C++14" />
  <img src="https://img.shields.io/badge/OpenGL-3.3%20Core-5586A4?style=plastic&logo=opengl&logoColor=white" alt="OpenGL 3.3" />
  <img src="https://img.shields.io/badge/GLFW-3.x-4D4D4D?style=plastic" alt="GLFW" />
  <img src="https://img.shields.io/badge/GLM-Math-00599C?style=plastic" alt="GLM" />
  <img src="https://img.shields.io/badge/Linux-FCC624?style=plastic&logo=linux&logoColor=black" alt="Linux" />
  <img src="https://img.shields.io/badge/Windows-0078D6?style=plastic&logo=windows&logoColor=white" alt="Windows" />
</p>

<p align="center">
  <img src="documentation/images/demo.gif" alt="Demonstração Star Wars Phong Lighting" width="800" />
</p>

<details>
<summary>📸 Screenshot Estático</summary>
<p align="center">
  <img src="documentation/images/screenshot.png" alt="Screenshot Star Wars Phong Lighting" width="800" />
</p>
</details>

---

## ✨ Sobre o Projeto

Desenvolvido originalmente para a disciplina de **Computação Gráfica (FBI4007)** na **Universidade de Caxias do Sul (UCS)**, este projeto implementa o modelo clássico de **iluminação Phong** em uma cena 3D orientada a objetos inspirada em Star Wars, contendo a **Estrela da Morte**, **TIE Fighters**, **X-Wings** (asas abertas e fechadas), primitivas geométricas texturizadas e uma **Skybox** procedural de estrelas.

Todas as geometrias iluminadas compartilham o layout de vértice de 8 floats (`posição + normal + UV`), com transformação de normais via `mat3(transpose(inverse(model)))` nos shaders GLSL 330 core para manter o sombreamento correto mesmo sob escala não-uniforme.

```mermaid
flowchart LR
    A["Malhas 3D<br/>(pos, normal, uv)"] --> B["Vertex Shader<br/>(shaders/phong.vert)"]
    B --> C["Matriz Normal<br/>transpose(inverse(model))"]
    C --> D["Fragment Shader<br/>(shaders/phong.frag)"]
    E["Luz Pontual e Câmera<br/>(I/J/K/L/U/O, 1-6, Mouse)"] --> D
    D --> F["Ambiente + Difusa + Especular"]
    G["Skybox Procedural<br/>(shaders/skybox.*)"] --> H["Frame Final"]
    F --> H
```

## 🚀 Principais Recursos

- **Iluminação Phong em tempo real:** componentes ambiente, difusa e especular calculadas por fragmento em GLSL 330 core.
- **Modelos 3D compostos:** hierarquia orientada a objetos (`Object`) com `Cube`, `Sphere`, `Cylinder`, `Hexagon`, `HexagonalPrism`, `Plate`, `TieWing`, `TieFighter`, `XWing` e `XWingClosed`.
- **Controles interativos de luz:** movimentação da fonte de luz nos eixos X, Y e Z e ajuste ao vivo de cada componente Phong.
- **Câmera independente de FPS:** movimentação com `deltaTime`, rotação com botão direito do mouse, zoom (FOV) pelo scroll e proporção responsiva ao redimensionar a janela.
- **Multiplataforma:** compilação pronta para **Linux** e **Windows** via `Makefile`, `CMakeLists.txt`, tasks do VS Code e CI no GitHub Actions.

## 📦 Início Rápido

### Dependências

- **Compilador C++14** (`g++` / MinGW-w64)
- **OpenGL 3.3+**
- **GLFW 3.x**, **GLEW**, **GLM**

### Linux (Ubuntu / Debian)

```bash
sudo apt-get update
sudo apt-get install -y g++ make libgl1-mesa-dev libglu1-mesa-dev libglew-dev libglfw3-dev libglm-dev

git clone https://github.com/bomrafinha/star-wars-phong-lighting.git
cd star-wars-phong-lighting
make
make run
```

### Windows (MSYS2 UCRT64)

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-make mingw-w64-ucrt-x86_64-glew mingw-w64-ucrt-x86_64-glfw mingw-w64-ucrt-x86_64-glm

git clone https://github.com/bomrafinha/star-wars-phong-lighting.git
cd star-wars-phong-lighting
mingw32-make
./build/star-wars-phong-lighting.exe
```

### CMake (Linux e Windows)

```bash
cmake -B build
cmake --build build
```

> Ao usar `make`, execute o binário a partir da raiz do repositório para que os caminhos relativos (`shaders/` e `assets/textures/`) sejam resolvidos corretamente. O CMake copia ambas as pastas automaticamente para o diretório de saída.

## 🎮 Controles

| Ação | Tecla / Entrada |
| :--- | :--- |
| Mover câmera frente / trás | `W` / `S` |
| Mover câmera esquerda / direita | `A` / `D` |
| Mover câmera cima / baixo | `E` / `C` |
| Rotacionar câmera | Segurar **Botão Direito do Mouse** + mover |
| Zoom (FOV) | **Scroll do Mouse** |
| Resetar câmera | `R` |
| Mover luz X / Y / Z | `J`/`L` · `I`/`K` · `U`/`O` |
| Ajustar luz **Ambiente** | `1` (diminuir) / `2` (aumentar) |
| Ajustar luz **Difusa** | `3` (diminuir) / `4` (aumentar) |
| Ajustar luz **Especular** | `5` (diminuir) / `6` (aumentar) |
| Resetar posição e intensidades da luz | `T` |
| Sair | `ESC` |

## 📂 Estrutura do Projeto

```text
star-wars-phong-lighting/
├── .agents/                    # Regras do Antigravity e ponteiro de skills
├── .github/                    # Instruções Copilot, regras, skills e workflow de CI
├── .vscode/                    # Build, execução, debug e IntelliSense multiplataforma
├── assets/textures/            # Texturas PNG/JPG carregadas em tempo de execução
├── documentation/              # Arquitetura, guias e especificação original
├── include/                    # Cabeçalhos C++ e stb_image.h
├── shaders/                    # Shaders GLSL 330 core (phong.* e skybox.*)
├── src/                        # Arquivos de implementação C++
├── CMakeLists.txt              # Build multiplataforma via CMake
├── Makefile                    # Makefile para Linux e MinGW-w64
├── AGENTS.md                   # Instruções universais para agentes de IA
└── GEMINI.md                   # Arquivo ponte apontando para AGENTS.md
```

## 📚 Documentação

- [Arquitetura e Fluxo (PT-BR)](documentation/pt-BR/architecture.md)
- [Guia de Iluminação Phong (PT-BR)](documentation/pt-BR/lighting-guide.md)
- [Architecture Overview (EN)](documentation/en/architecture.md)
- [Arquitectura del Proyecto (ES)](documentation/es/architecture.md)
- [Especificação Original (PDF)](documentation/specifications/project-specification.pdf)

## 👨‍💻 Autor

Desenvolvido por **Rafael Rossa** (`@bomrafinha`) — Computação Gráfica (FBI4007), Universidade de Caxias do Sul (UCS).

- GitHub: [github.com/bomrafinha](https://github.com/bomrafinha)
