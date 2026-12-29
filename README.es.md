<p align="center">
  <a href="README.md"><img src="https://img.shields.io/badge/English-EN-0052CC?style=plastic" alt="English" /></a>
  <a href="README.pt-BR.md"><img src="https://img.shields.io/badge/Portugu%C3%AAs-Brasil-009C3B?style=plastic" alt="Português (Brasil)" /></a>
  <img src="https://img.shields.io/badge/Idioma-Espa%C3%B1ol%20(Actual)-AA151B?style=plastic" alt="Español" />
</p>

<h1 align="center">Star Wars Phong Lighting</h1>

<p align="center">
  Escena espacial 3D interactiva de Star Wars con <strong>iluminación Phong</strong> en tiempo real (ambiente, difusa y especular), movimiento dinámico de la luz y cámara libre en C++14 y OpenGL 3.3 Core Profile.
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
  <img src="https://img.shields.io/badge/Status-Active-brightgreen?style=plastic" alt="Estado: Activo" />
  <img src="https://img.shields.io/badge/Academic-UCS-purple?style=plastic" alt="Académico: UCS" />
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
  <img src="documentation/images/demo.gif" alt="Demostración Star Wars Phong Lighting" width="800" />
</p>

<details>
<summary>📸 Captura Estática</summary>
<p align="center">
  <img src="documentation/images/screenshot.png" alt="Captura Star Wars Phong Lighting" width="800" />
</p>
</details>

---

## ✨ Acerca del Proyecto

Desarrollado originalmente para la asignatura de **Computación Gráfica (FBI4007)** en la **Universidad de Caxias do Sul (UCS)**, este proyecto implementa el modelo clásico de **iluminación Phong** sobre una escena 3D orientada a objetos inspirada en Star Wars, con la **Estrella de la Muerte**, **TIE Fighters**, **X-Wings** (alas abiertas y cerradas), primitivas geométricas texturizadas y una **Skybox** procedural de estrellas.

Todas las geometrías iluminadas utilizan un formato unificado de 8 floats por vértice (`posición + normal + UV`), transformado con la matriz normal `mat3(transpose(inverse(model)))` en shaders GLSL 330 core para preservar la iluminación incluso bajo escalas no uniformes.

```mermaid
flowchart LR
    A["Mallas 3D<br/>(pos, normal, uv)"] --> B["Vertex Shader<br/>(shaders/phong.vert)"]
    B --> C["Matriz Normal<br/>transpose(inverse(model))"]
    C --> D["Fragment Shader<br/>(shaders/phong.frag)"]
    E["Luz Puntual y Cámara<br/>(I/J/K/L/U/O, 1-6, Ratón)"] --> D
    D --> F["Ambiente + Difusa + Especular"]
    G["Skybox Procedural<br/>(shaders/skybox.*)"] --> H["Frame Final"]
    F --> H
```

## 🚀 Características Principales

- **Iluminación Phong en tiempo real:** componentes ambiente, difusa y especular calculadas por fragmento en GLSL 330 core.
- **Modelos 3D compuestos:** jerarquía orientada a objetos (`Object`) con `Cube`, `Sphere`, `Cylinder`, `Hexagon`, `HexagonalPrism`, `Plate`, `TieWing`, `TieFighter`, `XWing` y `XWingClosed`.
- **Controles interactivos de luz:** movimiento de la luz puntual en los ejes X, Y y Z y ajuste en tiempo real de cada componente Phong.
- **Cámara independiente de FPS:** movimiento basado en `deltaTime`, rotación con botón derecho del ratón, zoom (FOV) con scroll y relación de aspecto adaptable al redimensionar la ventana.
- **Multiplataforma:** compilación lista para **Linux** y **Windows** mediante `Makefile`, `CMakeLists.txt`, tareas de VS Code y CI en GitHub Actions.

## 📦 Inicio Rápido

### Dependencias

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

### CMake (Linux y Windows)

```bash
cmake -B build
cmake --build build
```

> Al usar `make`, ejecuta el binario desde la raíz del repositorio para que las rutas relativas (`shaders/` y `assets/textures/`) se resuelvan correctamente. CMake copia ambas carpetas automáticamente junto al ejecutable.

## 🎮 Controles

| Acción | Tecla / Entrada |
| :--- | :--- |
| Mover cámara adelante / atrás | `W` / `S` |
| Mover cámara izquierda / derecha | `A` / `D` |
| Mover cámara arriba / abajo | `E` / `C` |
| Rotar cámara | Mantener **Botón Derecho del Ratón** + mover |
| Zoom (FOV) | **Rueda del Ratón** |
| Restablecer cámara | `R` |
| Mover luz X / Y / Z | `J`/`L` · `I`/`K` · `U`/`O` |
| Ajustar luz **Ambiente** | `1` (reducir) / `2` (aumentar) |
| Ajustar luz **Difusa** | `3` (reducir) / `4` (aumentar) |
| Ajustar luz **Especular** | `5` (reducir) / `6` (aumentar) |
| Restablecer posición e intensidades de la luz | `T` |
| Salir | `ESC` |

## 📂 Estructura del Proyecto

```text
star-wars-phong-lighting/
├── .agents/                    # Reglas de Antigravity y enlace a skills
├── .github/                    # Instrucciones Copilot, reglas, skills y workflow CI
├── .vscode/                    # Build, ejecución, debug e IntelliSense multiplataforma
├── assets/textures/            # Texturas PNG/JPG cargadas en tiempo de ejecución
├── documentation/              # Arquitectura, guías y especificación original (PT-BR)
├── include/                    # Encabezados C++ y stb_image.h
├── shaders/                    # Shaders GLSL 330 core (phong.* y skybox.*)
├── src/                        # Archivos de implementación C++
├── CMakeLists.txt              # Build multiplataforma con CMake
├── Makefile                    # Makefile para Linux y MinGW-w64
├── AGENTS.md                   # Instrucciones universales para agentes de IA
└── GEMINI.md                   # Archivo puente apuntando a AGENTS.md
```

## 📚 Documentación

- [Arquitectura del Proyecto (ES)](documentation/es/architecture.md)
- [Architecture Overview (EN)](documentation/en/architecture.md)
- [Arquitetura e Fluxo (PT-BR)](documentation/pt-BR/architecture.md)
- [Guia de Iluminação Phong (PT-BR)](documentation/pt-BR/lighting-guide.md)
- [Especificación Original *(Portugués)*](documentation/specifications/project-specification.pdf)

## 👨‍💻 Autor

Desarrollado por **Rafael Rossa** (`@bomrafinha`) — Computación Gráfica (FBI4007), Universidad de Caxias do Sul (UCS).

- GitHub: [github.com/bomrafinha](https://github.com/bomrafinha)
