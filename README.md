<p align="center">
  <img src="https://img.shields.io/badge/Language-English%20(Current)-0052CC?style=plastic" alt="English" />
  <a href="README.pt-BR.md"><img src="https://img.shields.io/badge/Portugu%C3%AAs-Brasil-009C3B?style=plastic" alt="Português (Brasil)" /></a>
  <a href="README.es.md"><img src="https://img.shields.io/badge/Espa%C3%B1ol-ES-AA151B?style=plastic" alt="Español" /></a>
</p>

<h1 align="center">Star Wars Phong Lighting</h1>

<p align="center">
  Interactive 3D Star Wars space scene with real-time <strong>Phong lighting</strong> (Ambient, Diffuse, and Specular), dynamic light movement, and free camera navigation built in C++14 and OpenGL 3.3 Core Profile.
</p>

<p align="center">
  <a href="https://github.com/bomrafinha/star-wars-phong-lighting/releases">
    <img src="https://img.shields.io/github/v/release/bomrafinha/star-wars-phong-lighting?style=plastic&color=brightgreen" alt="Release" />
  </a>
  <a href="https://github.com/bomrafinha/star-wars-phong-lighting/actions/workflows/build.yml">
    <img src="https://img.shields.io/github/actions/workflow/status/bomrafinha/star-wars-phong-lighting/build.yml?style=plastic&logo=githubactions&logoColor=white&label=CI" alt="CI" />
  </a>
  <a href="https://github.com/bomrafinha/star-wars-phong-lighting/commits/master">
    <img src="https://img.shields.io/github/last-commit/bomrafinha/star-wars-phong-lighting?style=plastic&color=blue" alt="Last Commit" />
  </a>
  <a href="https://github.com/bomrafinha/star-wars-phong-lighting/stargazers">
    <img src="https://img.shields.io/github/stars/bomrafinha/star-wars-phong-lighting?style=plastic&color=yellow" alt="Stars" />
  </a>
  <a href="https://github.com/bomrafinha/star-wars-phong-lighting/issues">
    <img src="https://img.shields.io/github/issues/bomrafinha/star-wars-phong-lighting?style=plastic&color=orange" alt="Issues" />
  </a>
  <img src="https://img.shields.io/badge/Status-Active-brightgreen?style=plastic" alt="Status: Active" />
  <img src="https://img.shields.io/badge/Academic-UCS-purple?style=plastic" alt="Academic: UCS" />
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
  <img src="documentation/images/demo.gif" alt="Star Wars Phong Lighting Demo" width="800" />
</p>

<details>
<summary>📸 Static Screenshot</summary>
<p align="center">
  <img src="documentation/images/screenshot.png" alt="Star Wars Phong Lighting Screenshot" width="800" />
</p>
</details>

---

## ✨ About the Project

Originally developed for the **Computer Graphics (FBI4007)** course at the **University of Caxias do Sul (UCS)**, this project implements the classic **Phong illumination model** over an object-oriented 3D Star Wars scene featuring the **Death Star**, **TIE Fighters**, **X-Wings** (open and closed wings), textured geometric primitives, and a procedural starfield **Skybox**.

All lit geometries use a unified 8-float vertex layout (`position + normal + UV`), transformed with the normal matrix `mat3(transpose(inverse(model)))` in GLSL 330 core shaders so lighting stays accurate even under non-uniform scaling.

```mermaid
flowchart LR
    A["3D Meshes<br/>(pos, normal, uv)"] --> B["Vertex Shader<br/>(shaders/phong.vert)"]
    B --> C["Normal Matrix<br/>transpose(inverse(model))"]
    C --> D["Fragment Shader<br/>(shaders/phong.frag)"]
    E["Point Light & Camera<br/>(I/J/K/L/U/O, 1-6, Mouse)"] --> D
    D --> F["Ambient + Diffuse + Specular"]
    G["Procedural Skybox<br/>(shaders/skybox.*)"] --> H["Final Frame"]
    F --> H
```

## 🚀 Key Features

- **Real-time Phong Shading:** Ambient, diffuse, and specular components computed per fragment in GLSL 330 core.
- **Composed 3D Models:** Object-oriented hierarchy (`Object` base class) with `Cube`, `Sphere`, `Cylinder`, `Hexagon`, `HexagonalPrism`, `Plate`, `TieWing`, `TieFighter`, `XWing`, and `XWingClosed`.
- **Interactive Light Controls:** Move the point light along X, Y, and Z axes and tune each Phong component's intensity live.
- **Frame-rate Independent Camera:** Smooth `deltaTime`-based movement, right-mouse-button look, scroll-wheel zoom (FOV), and responsive window aspect ratio.
- **Cross-platform Setup:** Builds cleanly on **Linux** and **Windows** via `Makefile`, `CMakeLists.txt`, VS Code tasks, and GitHub Actions CI.

## 📦 Quick Start

### Dependencies

- **C++14 compiler** (`g++` / MinGW-w64)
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

### CMake (Linux & Windows)

```bash
cmake -B build
cmake --build build
```

> Always run the executable from the repository root when using `make` so relative paths (`shaders/` and `assets/textures/`) resolve properly. CMake automatically copies both folders next to the binary.

## 🎮 Controls

| Action | Key / Input |
| :--- | :--- |
| Move camera forward / backward | `W` / `S` |
| Move camera left / right | `A` / `D` |
| Move camera up / down | `E` / `C` |
| Rotate camera | Hold **Right Mouse Button** + move |
| Zoom (FOV) | **Mouse Scroll Wheel** |
| Reset camera | `R` |
| Move light X / Y / Z | `J`/`L` · `I`/`K` · `U`/`O` |
| Adjust **Ambient** intensity | `1` (decrease) / `2` (increase) |
| Adjust **Diffuse** intensity | `3` (decrease) / `4` (increase) |
| Adjust **Specular** intensity | `5` (decrease) / `6` (increase) |
| Reset light position & intensities | `T` |
| Quit | `ESC` |

## 📂 Project Structure

```text
star-wars-phong-lighting/
├── .agents/                    # Antigravity rules and shared skills pointer
├── .github/                    # Copilot instructions, rules, skills, and CI workflow
├── .vscode/                    # Cross-platform build, run, debug, and IntelliSense
├── assets/textures/            # Active PNG/JPG textures loaded at runtime
├── documentation/              # Architecture, guides, and original specification (PT-BR)
├── include/                    # C++ headers and stb_image.h
├── shaders/                    # GLSL 330 core shaders (phong.* and skybox.*)
├── src/                        # C++ implementation files
├── CMakeLists.txt              # Cross-platform CMake build
├── Makefile                    # Linux / MinGW-w64 Makefile
├── AGENTS.md                   # Universal AI agent instructions
└── GEMINI.md                   # Bridge file pointing to AGENTS.md
```

## 📚 Documentation

- [Architecture Overview (EN)](documentation/en/architecture.md)
- [Arquitetura e Fluxo (PT-BR)](documentation/pt-BR/architecture.md)
- [Arquitectura del Proyecto (ES)](documentation/es/architecture.md)
- [Guia de Iluminação Phong (PT-BR)](documentation/pt-BR/lighting-guide.md)
- [Original Specification PDF *(Portuguese)*](documentation/specifications/project-specification.pdf)

## 👨‍💻 Author

Developed by **Rafael Rossa** (`@bomrafinha`) — Computer Graphics (FBI4007), University of Caxias do Sul (UCS).

- GitHub: [github.com/bomrafinha](https://github.com/bomrafinha)
